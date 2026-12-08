// Sparse Texture Updating
//
// when svtex updates pages, the page table updates may be sparse.
// this module tracks them and avoids having to download everything
// AND avoids having to download individual pages if possible

#include "all.h"
#include "svt_sparsetex.h"
#include "prof.h"

// SIMPLE is more efficient and seems to produce acceptable results.
#define SIMPLE

#ifndef SIMPLE
#define NUM_BLOCKS_PER_REGION   4
#define REGION_LOG2             6
#else
#define NUM_BLOCKS_PER_REGION   1
#define REGION_LOG2             4
#endif

#define REGION_SIZE             (1 << REGION_LOG2)
#define REGION_MASK             (REGION_SIZE-1)

typedef struct
{
   uint8 x0,y0,x1,y1;
} sparseblock;

struct svt_sparseupdater_st
{
   int w,h;
   #ifdef SIMPLE
   sparseblock *b;
   #else
   sparseblock **b;
   #endif
};

svt_sparseupdater *svt_sparse_new(int w, int h)
{
   svt_sparseupdater *p = malloc(sizeof(*p));
   p->w = (w >> REGION_LOG2)+1;
   p->h = (h >> REGION_LOG2)+1;
   p->b = calloc(sizeof(*p->b), p->w * p->h);
   #ifdef SIMPLE
   { int i;
   for (i=0; i < p->w * p->h; ++i)
      p->b[i].x0 = REGION_SIZE,
      p->b[i].x1 = 0;
   }
   #endif
   return p;
}

#ifndef SIMPLE
sparseblock *svt_sparse_getblock(void)
{
   return calloc(sizeof(sparseblock), NUM_BLOCKS_PER_REGION);
}
#endif

static void sparsemerge(sparseblock *b, int x0, int y0, int x1, int y1)
{
   b->x0 = min(b->x0, x0);
   b->x1 = max(b->x1, x1);
   b->y0 = min(b->y0, y0);
   b->y1 = max(b->y1, y1);
}

static int merge_best(sparseblock *all, int n);

void svt_sparse_add(svt_sparseupdater *p, int x, int y)
{  Prof_Begin(svt_sparse_add)
   int rx = x >> REGION_LOG2;
   int ry = y >> REGION_LOG2;
   int n = ry * p->w + rx;
   sparseblock *s;
   #ifdef SIMPLE
   s = &p->b[n];
   #else
   int i;
   s = p->b[n];
   #endif
   x &= REGION_MASK;
   y &= REGION_MASK;

   #ifdef SIMPLE
   sparsemerge(s,x,y,x+1,y+1);
   #else
   if (s == NULL) {
      s = p->b[n] = svt_sparse_getblock();
   } else {
      // if it's already contained, return
      for (i=0; i < NUM_BLOCKS_PER_REGION; ++i)
         if (s[i].x0 <= x && x < s[i].x1 && s[i].y0 <= y && y < s[i].y1) {
            Prof_End
            return;
         }
      // if it's flush, merge
      for (i=0; i < NUM_BLOCKS_PER_REGION; ++i) {
         if ((s[i].x0 <= x && x < s[i].x1 && s[i].y0-1 <= y && y < s[i].y1+1) ||
             (s[i].x0-1 <= x && x < s[i].x1+1 && s[i].y0 <= y && y < s[i].y1)) {
            sparsemerge(&s[i], x,y,x+1,y+1);
            Prof_End
            return;
         }
      }
   }

   // if there's an empty slot, put it in
   for (i=0; i < NUM_BLOCKS_PER_REGION; ++i)
      if (s[i].x0 == s[i].x1) {
         s[i].x0 = x;
         s[i].y0 = y;
         s[i].x1 = x+1;
         s[i].y1 = y+1;
         Prof_End
         return;
      }

   // finally, nothing was mergeable, so build a temporary list, and merge the best pair
   {
      uint32 a,b;
      int n;
      sparseblock all[NUM_BLOCKS_PER_REGION+1];
      all[0].x0 = x;
      all[0].y0 = y;
      all[0].x1 = x+1;
      all[0].y1 = y+1;
      memcpy(all+1, s, NUM_BLOCKS_PER_REGION * sizeof(*s));

      n = merge_best(all, NUM_BLOCKS_PER_REGION+1);
      // n is the one that was deleted
      a = ((uint32 *) s)[-1];
      b = *(uint32 *)(s+NUM_BLOCKS_PER_REGION);
      memcpy(s, all, sizeof(sparseblock)*n);
      memcpy(&s[n], &all[n+1], sizeof(sparseblock) * (NUM_BLOCKS_PER_REGION+1-(n+1)));
      assert(a == ((uint32 *) s)[-1]);
      assert(b == *(uint32 *)(s+NUM_BLOCKS_PER_REGION));
   }
   #endif
   Prof_End
}

#ifndef SIMPLE
static int merge_best(sparseblock *all, int n)
{
   int b1=0,b2=0, best_wastage=255*255;
   int area[NUM_BLOCKS_PER_REGION+1];
   int i,j;
   for (i=0; i < n; ++i)
      area[i] = (all[i].x1 - all[i].x0) * (all[i].y1 - all[i].y0);
   for (j=0; j < n; ++j) {
      for (i=j+1; i < n; ++i) {
         int x0 = min(all[i].x0, all[j].x0);
         int y0 = min(all[i].y0, all[j].y0);
         int x1 = max(all[i].x1, all[j].x1);
         int y1 = max(all[i].y1, all[j].y1);
         int a = (x1-x0)*(y1-y0);
         int w = a - area[i] - area[j];
         if (w < best_wastage) {
            best_wastage = w;
            b1 = i;
            b2 = j;
         }
      }
   }
   assert(b1 != b2);
   i = b1;
   j = b2;
   all[i].x0 = min(all[i].x0, all[j].x0);
   all[i].y0 = min(all[i].y0, all[j].y0);
   all[i].x1 = max(all[i].x1, all[j].x1);
   all[i].y1 = max(all[i].y1, all[j].y1);
   return j;
}
#endif

void svt_sparse_process_blocks(svt_sparseupdater *p, void (*func)(int,int,int,int,void *data), void *data)
{  Prof_Begin(svt_sparse_process_blocks)
   int i,j;
   #ifdef SIMPLE
   sparseblock *b = p->b;
   #else
   sparseblock **b = p->b;
   #endif
   for (j=0; j < p->h; ++j)
   for (i=0; i < p->w; ++i) {
      #ifdef SIMPLE
      if (b->x0 < b->x1) {
         int x = (i << REGION_LOG2), y = (j << REGION_LOG2);
         func(x+b->x0, y+b->y0, x+b->x1, y+b->y1, data);
         b->x0 = REGION_SIZE;
         b->x1 = 0;
      }
      #else
      if (*b) {
         int x = (i << REGION_LOG2), y = (j << REGION_LOG2), k;
         sparseblock *q = *b;
         for (k=0; k < NUM_BLOCKS_PER_REGION; ++k)
            if (q[k].x0 != q[k].x1)
               func(x+q[k].x0, y+q[k].y0, x+q[k].x1, y+q[k].y1, data);
         free(q);
         *b = NULL;
      }
      #endif
      ++b;
   }
   Prof_End
}
