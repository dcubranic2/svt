#include <string.h>
#include <assert.h>
#include "all.h"
#include "pgen_bitmap.h"
#include "stb_image.h"
#include "prof.h"

#define pixel(b,x,y)   ((b)->pixels + (x)*(b)->channels + (y)*(b)->stride_in_bytes)

pgen_bitmap pgen_bitmap_load(char *filename, int comp)
{
   pgen_bitmap b;
   b.pixels = stbi_load(filename, &b.w, &b.h, NULL, comp);
   if (b.pixels) {
      b.channels = comp;
      b.stride_in_bytes = comp * b.w;
      b.premul = 0;
   }
   return b;
}

pgen_bitmap pgen_bitmap_make4(int w, int h, uint8 *data, int stride)
{
   pgen_bitmap b;
   b.w = w;
   b.h = h;
   b.pixels = data;
   b.stride_in_bytes = stride ? stride : w*4;
   b.channels = 4;
   b.premul = 0;
   return b;
}

pgen_bitmap pgen_bitmap_make1(int w, int h, uint8 *data, int stride)
{
   pgen_bitmap b;
   b.w = w;
   b.h = h;
   b.pixels = data;
   b.stride_in_bytes = stride ? stride : w;
   b.channels = 1;
   b.premul = 0;
   return b;
}

pgen_bitmap pgen_bitmap_alloc4(int w, int h)
{
   uint8 *data = malloc(sizeof(*data) * w * h * 4);
   return pgen_bitmap_make4(w,h,data,0);
}

pgen_bitmap pgen_bitmap_alloc1(int w, int h)
{
   uint8 *data = malloc(sizeof(*data) * w * h * 1);
   return pgen_bitmap_make1(w,h,data,0);
}

void pgen_bitmap_premultiply(pgen_bitmap *image, pgen_bitmap *alpha)
{
   int i,j;
   assert(image->w == alpha->w && image->h == alpha->h);
   assert(image->channels == 4);
   assert(image->premul == 0);
   for (j=0; j < image->h; ++j) {
      for (i=0; i < image->w; ++i) {
         uint8 *p = pixel(image,i,j);
         int a = pixel(alpha,i,j) [ alpha->channels - 1 ];
         if (a >= 128) ++a;
         p[0] = (p[0] * a) >> 8;
         p[1] = (p[1] * a) >> 8;
         p[2] = (p[2] * a) >> 8;
         if (image != alpha)
            p[3] = (p[3] * a) >> 8;
      }
   }
   image->premul = 1;
}

pgen_bitmap pgen_bitmap_subregion(pgen_bitmap *b, int x, int y, int w, int h)
{
   pgen_bitmap z = { 0 };
   if (x >= b->w || y >= b->h) return z;
   if (x+w <= 0 || y+h <= 0) return z;
   if (x < 0) { w += x; x = 0; }
   if (y < 0) { h += y; y = 0; }
   if (x+w > b->w) { w = b->w - x; }
   if (y+h > b->h) { h = b->h - y; }
   z.w = w;
   z.h = h;
   z.pixels = pixel(b,x,y);
   z.channels = b->channels;
   z.stride_in_bytes = b->stride_in_bytes;
   z.premul = b->premul;
   return z;
}

#define MMX __declspec(align(8))

MMX short c256[4] = { 256,256,256,256 };

// @TODO: make mmx do loops
static void mmx_overlay(uint8 *p, uint8 *q)
{
   __asm {
      pxor       mm0,mm0
      mov        eax,p
      mov        ebx,q
      punpcklbw  mm0,[eax]   // in high bits

      pxor       mm1,mm1
      punpcklbw  mm1,[ebx]   // in high bits

      // expand alpha from 0..255 to 0..256
      movq       mm2,c256
      movq       mm3,mm0
      psrlw      mm3,8
      movq       mm4,mm0
      psrlw      mm4,15
      psubw      mm2,mm3
      psubw      mm2,mm4
      pshufw     mm2,mm2,255

      psrlw      mm1,8
      pmullw     mm2,mm1
      paddw      mm2,mm0

      movq       mm7,mm2
      psrlw      mm7,8

      packuswb   mm7,mm7
      movd      [ebx],mm7

      emms       
   }
}

static void mmx_overlay4(uint8 *p, uint8 *q)
{
   __asm {
      pxor       mm0,mm0
      pxor       mm5,mm5
      pxor       mm6,mm6
      pxor       mm7,mm7
      mov        eax,p
      mov        ebx,q

      // we need to expand alpha values from 0..255 to 0..256...
      // we'll do that for four pixels in parallel...

      // load the pixels
      punpcklbw  mm0,[eax]     // A0 00 xx xx xx xx xx xx
      punpcklbw  mm5,[eax+4]   // A1 00 xx xx xx xx xx xx
      punpcklbw  mm6,[eax+8]   // A2 00 xx xx xx xx xx xx
      punpcklbw  mm7,[eax+12]  // A3 00 xx xx xx xx xx xx

      // merge alpha from each into mm7
      punpckhbw  mm6,mm0       // A0 A2 00 00 xx xx xx xx
      punpckhbw  mm7,mm5       // A1 A3 00 00 xx xx xx xx
      punpckhbw  mm7,mm6       // A0 A1 A2 A3 0  0   0  0
      pxor       mm4,mm4
      punpckhbw  mm7,mm4       //  0 A0  0 A1 0  A2  0 A3

      // now compute 256-(a + (a >> 7)) in parallel (we
      // compute 256- because we need this for the alpha
      // blend calc because I was too lazy to do it right)
      movq       mm6,c256
      movq       mm3,mm7
      movq       mm4,mm7
      psrlw      mm4,7
      psubw      mm6,mm3
      psubw      mm6,mm4

      //punpcklbw  mm0,[eax]  still have this in mm0 from alpha decode
      pshufw     mm2,mm6,255   // extract alpha for this
      punpcklbw  mm1,[ebx]   // in high bits
      psrlw      mm1,8
      pmullw     mm1,mm2
      paddw      mm1,mm0
      psrlw      mm1,8
      packuswb   mm1,mm1
      movd       [ebx],mm1

      //punpcklbw  mm0,[eax+4]  still have this in mm5 from alpha decode
      pshufw     mm2,mm6,170   // extract alpha for this
      punpcklbw  mm1,[ebx+4]   // in high bits
      psrlw      mm1,8
      pmullw     mm1,mm2
      paddw      mm1,mm5
      psrlw      mm1,8
      packuswb   mm1,mm1
      movd       [ebx+4],mm1

      punpcklbw  mm0,[eax+8]
      pshufw     mm2,mm6,85   // extract alpha for this
      punpcklbw  mm1,[ebx+8]   // in high bits
      psrlw      mm1,8
      pmullw     mm1,mm2
      paddw      mm1,mm0
      psrlw      mm1,8
      packuswb   mm1,mm1
      movd       [ebx+8],mm1

      punpcklbw  mm0,[eax+12]
      pshufw     mm2,mm6,0   // extract alpha for this
      punpcklbw  mm1,[ebx+12]   // in high bits
      psrlw      mm1,8
      pmullw     mm1,mm2
      paddw      mm1,mm0
      psrlw      mm1,8
      packuswb   mm1,mm1
      movd       [ebx+12],mm1

      emms       
   }
}

void pgen_bitmap_overlay(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw)
{
   Prof_Begin(svtb_overlay)
   int i,j;
   pgen_bitmap src;
   assert(src_raw->premul);
   assert(dest->channels == 4);
   assert(src_raw->channels == 4);
   // check if non-overlapping
   if (x >= dest->w || y >= dest->h) { Prof_End return; }
   if (x+src_raw->w <= 0 || y+src_raw->h <= 0) { Prof_End return; }
   // clip src to dest
   src = *src_raw;
   if (x < 0) { src.w += x; src.pixels += src.channels * -x; x = 0; }
   if (y < 0) { src.h += y; src.pixels += src.stride_in_bytes * -y; y = 0; }
   if (x+src.w > dest->w) { src.w = dest->w - x; }
   if (y+src.h > dest->h) { src.h = dest->h - y; }

   for (j=0; j < src.h; ++j) {
      for (i=0; i < src.w; ++i) {
         uint8 *p = pixel(&src,i,j);
         uint8 *q = pixel(dest,i+x,j+y);
         #if 1
         if (i+3 < src.w) {
            mmx_overlay4(p,q);
            i += 3;
         } else {
            mmx_overlay(p,q);
         }
         #else
         int a = p[3];
         if (!a) continue;
         if (a==255) memcpy(q,p,4);
         else 
         {
            int k;
            if (a >= 128) ++a;
            for (k=0; k < 4; ++k) {
               q[k] = ((q[k] * (256-a)) >> 8) + p[k];
            }
         }
         #endif
      }
   }
   Prof_End
}

void pgen_bitmap_overlay_dark(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw)
{
   Prof_Begin(svtb_overlay)
   int i,j;
   pgen_bitmap src;
   assert(src_raw->premul);
   assert(dest->channels == 4);
   assert(src_raw->channels == 4);
   // check if non-overlapping
   if (x >= dest->w || y >= dest->h) { Prof_End return; }
   if (x+src_raw->w <= 0 || y+src_raw->h <= 0) { Prof_End return; }
   // clip src to dest
   src = *src_raw;
   if (x < 0) { src.w += x; src.pixels += src.channels * -x; x = 0; }
   if (y < 0) { src.h += y; src.pixels += src.stride_in_bytes * -y; y = 0; }
   if (x+src.w > dest->w) { src.w = dest->w - x; }
   if (y+src.h > dest->h) { src.h = dest->h - y; }

   for (j=0; j < src.h; ++j) {
      for (i=0; i < src.w; ++i) {
         uint8 *p = pixel(&src,i,j);
         uint8 *q = pixel(dest,i+x,j+y);
         int a = p[3];
         if (!a) continue;
         if (a==255) {
            q[0] = p[0] >> 1;
            q[1] = p[1] >> 1;
            q[2] = p[2] >> 1;
         } else 
         {
            int k;
            if (a >= 128) ++a;
            for (k=0; k < 4; ++k) {
               q[k] = ((q[k] * (256-a)) >> 8) + (p[k]>>1);
            }
         }
      }
   }
   Prof_End
}

void pgen_bitmap_replace(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw)
{
   Prof_Begin(svtb_replace)
   int i,j;
   pgen_bitmap src;
   assert(dest->channels == src_raw->channels);
   // check if non-overlapping
   if (x >= dest->w || y >= dest->h) { Prof_End return; }
   if (x+src_raw->w <= 0 || y+src_raw->h <= 0) { Prof_End return; }
   // clip src to dest
   src = *src_raw;
   if (x < 0) { src.w += x; src.pixels += src.channels * -x; x = 0; }
   if (y < 0) { src.h += y; src.pixels += src.stride_in_bytes * -y; y = 0; }
   if (x+src.w > dest->w) { src.w = dest->w - x; }
   if (y+src.h > dest->h) { src.h = dest->h - y; }

   for (j=0; j < src.h; ++j) {
      for (i=0; i < src.w; ++i) {
         uint8 *p = pixel(&src,i,j);
         uint8 *q = pixel(dest,i+x,j+y);
         memcpy(q, p, dest->channels);
      }
   }
   Prof_End
}

void pgen_bitmap_overlay_a(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw, pgen_bitmap *src_alpha)
{
   Prof_Begin(svtb_overlay_a)
   int i,j,k, a_off;
   pgen_bitmap src, src_a;
   assert(dest->channels == src_raw->channels);
   assert(src_raw->premul == 0);
   // check if non-overlapping
   if (x >= dest->w || y >= dest->h) { Prof_End return; }
   if (x+src_raw->w <= 0 || y+src_raw->h <= 0) { Prof_End return; }
   // clip src to dest
   src = *src_raw;
   src_a = *src_alpha;
   if (x < 0) { src.w += x; src.pixels += src.channels * - x; src_a.w += x; src_a.pixels += src_a.channels * -x; x = 0; }
   if (y < 0) { src.h += y; src.pixels += src.stride_in_bytes * -y; src_a.h += y; src_a.pixels += src.stride_in_bytes * -y; y = 0; }
   if (x+src.w > dest->w) { src.w = dest->w - x; }
   if (y+src.h > dest->h) { src.h = dest->h - y; }

   a_off = src_a.channels - 1;
   for (j=0; j < src.h; ++j) {
      for (i=0; i < src.w; ++i) {
         uint8 *p = pixel(&src,i,j);
         uint8 *q = pixel(dest,i+x,j+y);
         int a = pixel(&src_a,i,j)[a_off];
         if (a) {
            if (a >= 128) ++a; 
            for (k=0; k < src.channels; ++k) {
               q[k] = (((q[k]-p[k]) * (256-a)) >> 8) + p[k];
            }
         }
      }
   }
   Prof_End
}

void pgen_bitmap_overlay_a_const(pgen_bitmap *dest, int x, int y, unsigned char *src, pgen_bitmap *src_alpha)
{
   Prof_Begin(svtb_overlay_a_const)
   int i,j,k, a_off;
   pgen_bitmap src_a;
   // check if non-overlapping
   if (x >= dest->w || y >= dest->h) { Prof_End return; }
   if (x+src_alpha->w <= 0 || y+src_alpha->h <= 0) { Prof_End return; }
   // clip src to dest
   src_a = *src_alpha;
   if (x < 0) { src_a.w += x; src_a.pixels += src_a.channels * -x; x = 0; }
   if (y < 0) { src_a.h += y; src_a.pixels += src_a.stride_in_bytes * -y; y = 0; }
   if (x+src_a.w > dest->w) { src_a.w = dest->w - x; }
   if (y+src_a.h > dest->h) { src_a.h = dest->h - y; }

   a_off = src_a.channels - 1;
   for (j=0; j < src_a.h; ++j) {
      for (i=0; i < src_a.w; ++i) {
         uint8 *q = pixel(dest,i+x,j+y);
         int a = pixel(&src_a,i,j)[a_off];
         if (a) {
            if (a >= 128) ++a; 
            for (k=0; k < 4; ++k) {
               q[k] = (((q[k]-src[k]) * (256-a)) >> 8) + src[k];
            }
         }
      }
   }
   Prof_End
}

void pgen_bitmap_set_pixel(pgen_bitmap *dest, int x, int y, uint8 *data)
{
   memcpy(pixel(dest,x,y), data, dest->channels);
}

void pgen_bitmap_set_pixel4(pgen_bitmap *dest, int x, int y, int r, int g, int b, int a)
{
   uint8 *p = pixel(dest,x,y);
   assert(dest->channels == 4);
   p[0] = r;
   p[1] = g;
   p[2] = b;
   p[3] = a;
}

static void average(uint8 *p1, uint8 *p2, int c)
{
   int i;
   for (i=0; i < c; ++i)
      p1[i] = (p1[i] + p2[i]) >> 1;
}

pgen_bitmap pgen_bitmap_mipmap(pgen_bitmap src)
{
   uint8 zero[4] = { 0,0,0,0 };
   int x,y, c = src.channels;
   pgen_bitmap dest;
   int w = (src.w+1) >> 1;
   int h = (src.h+1) >> 1;
   dest = src.channels == 1 ? pgen_bitmap_alloc1(w,h) : pgen_bitmap_alloc4(w,h);
   dest.premul = src.premul;
   for (y=0; y < h; ++y) {
      for (x=0; x < w; ++x) {
         uint8 color1[4],color2[4];
         uint8 *p = pixel(&src,x*2,y*2);
         uint8 *q = pixel(&dest,x,y);
         memcpy(color1, p, c);
         if (x*2+1 < src.w) average(color1, p+c, c);
         else if (src.premul) average(color1, zero, c);
         if (y*2+1 < src.h) {
            memcpy(color2,p+src.stride_in_bytes,c);
            if (x*2+1 < src.w) average(color2, p+src.stride_in_bytes+c, c);
            else if (src.premul) average(color2, zero, c);
            average(color1, color2, c);
         } else
            if (src.premul) average(color1, zero, c);
         memcpy(q, color1, c);
      }
   }
   return dest;
}


#define is_zero(p)   (*(uint32 *) (p) == 0)

// average this things drawn at (0,0), (0,1), (1,0), and (1,1),
// and compute the mipmap of that
uint8 mzero[4] = {0,0,0,0};
pgen_bitmap pgen_bitmap_mipmap_arbitrary(pgen_bitmap src)
{
   int x,y,i;
   pgen_bitmap dest;
   int w = (src.w+1) >> 1;
   int h = (src.h+1) >> 1;
   dest = pgen_bitmap_alloc4(w,h);
   dest.premul = src.premul;
   for (y=0; y < h; ++y) {
      for (x=0; x < w; ++x) {
         uint8 *s = pixel(&src,x*2,y*2);
         uint8 *q = pixel(&dest,x,y);

         // overall average:
         //    (4*p11 + 2*p12 + 2*p21 + 2*p01 + 2*p10 + p00 + p20 + p02 + p22)
         uint8 *p[3][3];
         p[1][0] = s - src.stride_in_bytes;
         p[1][1] = s;
         p[1][2] = s + src.stride_in_bytes;
         for (i=0; i < 3; ++i)
            p[0][i] = p[1][i] - 4,
            p[2][i] = p[1][i] + 4;

         if (x == 0) {
            for (i=0; i < 3; ++i) p[0][i] = mzero;
            for (i=0; i < 3; ++i) if (p[0][i] == NULL) x = p[0][i][0];
         }
         if (x*2 >= src.w)
            for (i=0; i < 3; ++i) p[1][i] = mzero;
         if (x*2+1 >= src.w)
            for (i=0; i < 3; ++i) p[2][i] = mzero;

         if (y == 0)
            for (i=0; i < 3; ++i) p[i][0] = mzero;
         if (y*2 >= src.h)
            for (i=0; i < 3; ++i) p[i][1] = mzero;
         if (y*2+1 >= src.h)
            for (i=0; i < 3; ++i) p[i][2] = mzero;

         for (i=0; i < 4; ++i) {
            int t = p[1][2][i] + p[2][1][i] + p[0][1][i] + p[1][0][i];
            q[i] = ((p[1][1][i]*4) + t+t + p[0][0][i] + p[0][2][i] + p[2][2][i] + p[2][0][i]) >> 4;
         }
      }
   }

   // trim edges if possible
   for (y=0; y < dest.h; ++y)
      if (!is_zero(pixel(&dest,dest.w-1,y)))
         break;
   if (y == dest.h)
      --dest.w;

   for (x=0; x < dest.w; ++x)
      if (!is_zero(pixel(&dest,x,dest.h-1)))
         break;
   if (x == dest.w)
      --dest.h;

   return dest;
}

pgen_bitmap pgen_bitmap_mipmap_arbitrary1(pgen_bitmap src)
{
   int x,y,i;
   pgen_bitmap dest;
   int w = (src.w+1) >> 1;
   int h = (src.h+1) >> 1;
   dest = pgen_bitmap_alloc1(w,h);
   for (y=0; y < h; ++y) {
      for (x=0; x < w; ++x) {
         uint8 *s = pixel(&src,x*2,y*2);
         uint8 *q = pixel(&dest,x,y);

         // overall average:
         //    (4*p11 + 2*p12 + 2*p21 + 2*p01 + 2*p10 + p00 + p20 + p02 + p22)
         uint8 *p[3][3];
         p[1][0] = s - src.stride_in_bytes;
         p[1][1] = s;
         p[1][2] = s + src.stride_in_bytes;
         for (i=0; i < 3; ++i)
            p[0][i] = p[1][i] - 1,
            p[2][i] = p[1][i] + 1;

         if (x == 0) {
            for (i=0; i < 3; ++i) p[0][i] = mzero;
            for (i=0; i < 3; ++i) if (p[0][i] == NULL) x = p[0][i][0];
         }
         if (x*2 >= src.w)
            for (i=0; i < 3; ++i) p[1][i] = mzero;
         if (x*2+1 >= src.w)
            for (i=0; i < 3; ++i) p[2][i] = mzero;

         if (y == 0)
            for (i=0; i < 3; ++i) p[i][0] = mzero;
         if (y*2 >= src.h)
            for (i=0; i < 3; ++i) p[i][1] = mzero;
         if (y*2+1 >= src.h)
            for (i=0; i < 3; ++i) p[i][2] = mzero;

         for (i=0; i < 1; ++i) {
            int t = p[1][2][i] + p[2][1][i] + p[0][1][i] + p[1][0][i];
            q[i] = ((p[1][1][i]*4) + t+t + p[0][0][i] + p[0][2][i] + p[2][2][i] + p[2][0][i]) >> 4;
         }
      }
   }

   // trim edges if possible
   for (y=0; y < dest.h; ++y)
      if (*pixel(&dest,dest.w-1,y))
         break;
   if (y == dest.h)
      --dest.w;

   for (x=0; x < dest.w; ++x)
      if (*pixel(&dest,x,dest.h-1))
         break;
   if (x == dest.w)
      --dest.h;

   return dest;
}

static Bool find_opaque_topleft(pgen_bitmap *src, int *x, int *y)
{
   if (pixel(src,0,0)[3] == 255) {
      *x = *y = 0;
      return True;
   }
   // @TODO
   assert(src->w < 4 && src->h < 4);
   return False;
}

static void find_opaque_bbox(pgen_bitmap *src, int x, int y, int *x2, int *y2)
{
   int max_x[2048], best_area, best_j, mx;
   int i,j,h = min(2048, src->h);
   for (j=y; j < h; ++j) {
      for (i=x; i < src->w; ++i)
         if (pixel(src,i,j)[3] != 255)
            break;
      max_x[j] = i-1;
      if (i-1 < x)
         break;
   }
   h = j;

   // now compute the effective area for each possible j
   mx = max_x[y];
   best_j = -1;
   best_area = 0;
   for (j=y; j < h; ++j) {
      int a;
      mx = min(max_x[j], mx);
      max_x[j] = mx;
      a = (mx-x+1) * (j-y+1);
      if (a > best_area) {
         best_area = a;
         best_j = j;
      }
   }
   if (best_j < 0) { 
      assert(0);
      *x2 = x;
      *y2 = y;
      return;
   }
   *x2 = max_x[best_j]+1;
   *y2 = best_j+1;
}

static void add_opt_item(pgen_bitmap_optimized *o, int x, int y, Bool opaque, pgen_bitmap bm)
{
   int n = o->num_bitmaps++;
   o->items[n].offx = x;
   o->items[n].offy = y;
   o->items[n].opaque = opaque;
   o->items[n].bm = bm;
}

pgen_bitmap_optimized pgen_bitmap_optimize(pgen_bitmap *src)
{
   pgen_bitmap_optimized o;
   int x,y;
   assert(src->premul);
   if (src->w > 16 && src->h > 16 && find_opaque_topleft(src, &x, &y)) {
      int x2,y2;
      o.num_bitmaps = 0;
      find_opaque_bbox(src, x, y, &x2, &y2);

      add_opt_item(&o, x,y, True, pgen_bitmap_subregion(src,x,y,x2-x,y2-y));
      if (x > 0)       add_opt_item(&o,  0, y, False, pgen_bitmap_subregion(src,0,y,x,y2));
      if (y > 0)       add_opt_item(&o,  0, 0, False, pgen_bitmap_subregion(src,0,0,src->w,y));
      if (x2 < src->w) add_opt_item(&o, x2, y, False, pgen_bitmap_subregion(src,x2,y,src->w-x2,y2-y));
      if (y2 < src->h) add_opt_item(&o,  x,y2, False, pgen_bitmap_subregion(src,0,y2,src->w-x,src->h-y));
   } else {
      // no opaque pixels
      o.items[0].bm = *src;
      o.items[0].offx = o.items[0].offy = 0;
      o.items[0].opaque = False;
      o.num_bitmaps = 1;
   }
   return o;
}

extern pgen_bitmap_overlay_opt(pgen_bitmap *dest, int x, int y, pgen_bitmap_optimized *src)
{
   int i;
   for (i=0; i < src->num_bitmaps; ++i) {
      int x2 = src->items[i].offx + x;
      int y2 = src->items[i].offy + y;
      if (src->items[i].opaque)
         pgen_bitmap_replace(dest, x2,y2, &src->items[i].bm);
      else
         pgen_bitmap_overlay(dest, x2,y2, &src->items[i].bm);
   }
}
