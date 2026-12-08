// manage terrain

#include "all.h"
#include "stb_image.h"

extern vec3f mnorm[257][257];
extern float map[257][257];
extern float mtc[257][257][2];
extern float mscale;

extern vec3f ttan[257][257];
extern vec3f btan[257][257];

extern float height_scale;


int r(int a, int b)
{
   return stb_rand() % (b-a) + a;
}

float map2[257][257];
void box_filter_map_tile(int x, int y)
{
   float total=0;
   int i,j;
   int SUPPORT=1;
   while (x-SUPPORT < 0 || y - SUPPORT < 0 || x + SUPPORT > 256 || y + SUPPORT > 256)
      --SUPPORT;
   assert(SUPPORT >= 0);
   for (j=-SUPPORT; j <= SUPPORT; ++j)
   for (i=-SUPPORT; i <= SUPPORT; ++i) {
      total += map[y+j][x+i];
   }
   total += 4*map[y][x];
   map2[y][x] = total / ((2*SUPPORT+1)*(2*SUPPORT+1) + 4);
}

void box_filter_map(void)
{
   int y,x;
   assert(sizeof(map) == sizeof(map2));
   for (y=0; y <= 256; ++y) {
      for (x=0; x <= 256; ++x) {
         box_filter_map_tile(x,y);
      }
   }
   memcpy(map, map2, sizeof(map));
}


void build_map(void)
{
#if 0
   memset(map, 0, sizeof(map));
   return;
#else
   int i,x,y;
   uint8 *data = stbi_load("data/map.png", &x, &y, NULL, 1);
   if (!data || x < 256 || y < 256) {
      for (i=0; i <= 256; ++i)
         map[0][i] = map[256][i] = map[i][0] = map[i][256] = 90;

      for (i=0; i < 200; ++i) {
         int a,b;
         int x;
         int y;
         int k;
         float h;
         k = r(2,5) * r(2,4) * r(1,3);
         x = r(k+6, 250-k);
         y = r(k+6, 250-k);

         h = r(20, 70) * k / 16;

         for (b = -k; b <= k; ++b)
         for (a = -k; a <= k; ++a) {
            int r = a*a + b*b;
            if (r < k*k) {
               float w = 1 - sqrt(r)/k;
               w = sin(w * 3.141592/2);
               map[y+b][x+a] += w * h;
            }
         }
      }
   } else {
      for (y=0; y <= 256; ++y)
         for (i=0; i <= 256; ++i)
            map[i][y] = data[y*x+i] * 1.5;

      for (i=0; i < 1; ++i)
         box_filter_map();
   }
#endif
}

// the following bunch of code tries to redistribute
// the texture coordinates over the surface to minimize
// distortion... in a really naive and ineffective way
float mtc2[257][257][2];

void process_line(int x, int y, int xs, int ys, int w)
{
   float total=0, t;
   int i;
   for (i=0; i < 256; ++i) {
      float dz = map[y+ys*(i+1)][x+xs*(i+1)] - map[y+ys*i][x+xs*i];
      total += sqrt(mscale*mscale + dz*dz);
      assert(total < 2000);
   }
   // now redistribute mtc[][][w] to match
   t = 0;
   for (i=0; i < 256; ++i) {
      float dz = map[y+ys*(i+1)][x+xs*(i+1)] - map[y+ys*i][x+xs*i];
      float dt = sqrt(mscale*mscale + dz*dz) / total;
      float p = 0.5;//stb_linear_remap(abs(i-128), 128,0, 0.8, 0.25);
      mtc[y+ys*i][x+xs*i][w] = stb_lerp(p, i/256.0, t);
      t += dt;
   }
   mtc[y+ys*i][x+xs*i][w] = 1;
}

void box_filter_mtc(int x, int y)
{
   float total[2]={0,0};
   int i,j;
   #define SUPPORT 3
   #define CENTRAL 2
   for (j=-SUPPORT; j <= SUPPORT; ++j)
   for (i=-SUPPORT; i <= SUPPORT; ++i) {
      int x2 = stb_clamp(x+i,0,256);
      int y2 = stb_clamp(y+j,0,256);
      total[0] += mtc[y2][x2][0];
      total[1] += mtc[y2][x2][1];
   }
   for (i=0; i < 2; ++i)
      mtc2[y][x][i] = (total[i] + CENTRAL*mtc[y][x][i]) / ((2*SUPPORT+1)*(2*SUPPORT+1) + CENTRAL);
}

void compute_map_tc(void)
{
#if 0
   int x,y;
   for (y=0; y <= 256; ++y)
   for (x=0; x <= 256; ++x) {
      mtc[y][x][0] = x / 256.0;
      mtc[y][x][1] = y / 256.0;
   }
#else
   int i,x;
   for (i=0; i <= 256; ++i) {
      process_line(0,i, 1,0, 0);
      process_line(i,0, 0,1, 1);
   }

   for (i=0; i < 4; ++i) {
      #if 1
      int y;
      for (y=0; y <= 256; ++y)
      for (x=0; x <= 256; ++x)
         box_filter_mtc(x,y);
      memcpy(mtc, mtc2, sizeof(mtc));
      #endif
      for (x=0; x <= 256; ++x) {
         mtc[0][x][0] = mtc[256][x][0] =
         mtc[x][0][1] = mtc[x][256][1] = x / 256.0;
         mtc[0][x][1] = mtc[x][0][0] = 0;
         mtc[256][x][1] = mtc[x][256][0] = 1;
      }
   }
#endif
}

vec3f pnorm[256][256];
void compute_map_normals(void)
{
   int x,y;
   float pos[4][3] = { { 0,0,0 }, { mscale,0,0 }, {mscale,mscale,0 }, { 0,mscale,0 } };
   float *pp[4] = { pos[0], pos[1], pos[2], pos[3] };
   for (y=0; y < 256; ++y)
   for (x=0; x < 256; ++x) {
      pos[0][2] = map[y][x];
      pos[1][2] = map[y][x+1];
      pos[2][2] = map[y+1][x+1];
      pos[3][2] = map[y+1][x];
      stb_newell_normal(&pnorm[y][x].x, 4, pp, FALSE);
   }
   for (x=1; x < 256; ++x) {
      vec3f_add(&mnorm[0][x], &pnorm[0][x], &pnorm[0][x+1]);
      vec3f_add(&mnorm[256][x], &pnorm[256][x], &pnorm[256][x+1]);
      vec3f_add(&mnorm[x][0], &pnorm[x][0], &pnorm[x+1][0]);
      vec3f_add(&mnorm[x][256], &pnorm[x][256], &pnorm[x+1][256]);
   }
   mnorm[0][0] = pnorm[0][0];
   mnorm[0][256] = pnorm[0][255];
   mnorm[256][0] = pnorm[255][0];
   mnorm[256][256] = pnorm[255][255];

   for (y=1; y < 256; ++y)
   for (x=1; x < 256; ++x) {
      vec3f p,q;
      vec3f_add(&p, &pnorm[y-1][x-1], &pnorm[y-1][x]);
      vec3f_add(&q, &pnorm[y][x-1], &pnorm[y][x]);
      vec3f_add(&mnorm[y][x], &p, &q);
   }

   for (y=0; y <= 256; ++y)
   for (x=0; x <= 256; ++x)
      vec3f_normeq(&mnorm[y][x]);
}

vec3f ptan[256][256];
vec3f ptan2[256][256];

void compute_map_tangents(void)
{
   int x,y;
   vec3f pos[4] = { { 0,0,0 }, { mscale,0,0 }, {mscale,mscale,0 }, { 0,mscale,0 } };
   for (y=0; y < 256; ++y)
   for (x=0; x < 256; ++x) {
      vec3f p,q;
      vec3f tu,tv;
      float fu1 = mtc[y][x+1][0] - mtc[y][x][0];
      float fu2 = mtc[y+1][x][0] - mtc[y][x][0];
      float fv1 = mtc[y][x+1][1] - mtc[y][x][1];
      float fv2 = mtc[y+1][x][1] - mtc[y][x][1];
      float fs;
      pos[0].z = map[y][x];
      pos[1].z = map[y][x+1];
      pos[2].z = map[y+1][x+1];
      pos[3].z = map[y+1][x];
      vec3f_sub(&p, &pos[1], &pos[0]);
      vec3f_sub(&q, &pos[3], &pos[0]);
      vec3f_scale(&tu, &p, fv2);
      vec3f_addeq_scale(&tu, &q, -fv1);
      vec3f_scale(&tv, &p, fu2);
      vec3f_addeq_scale(&tv, &q, -fu1);
      fs = fu1*fv2 - fu2*fv1;
      vec3f_scaleeq(&tu, 1.0/fs);
      vec3f_scaleeq(&tv, 1.0/fs);
      ptan[y][x] = tu;
      ptan2[y][x] = tv;
   }
   for (x=1; x < 256; ++x) {
      vec3f_add(&ttan[0][x], &ptan[0][x], &ptan[0][x+1]);
      vec3f_add(&ttan[256][x], &ptan[256][x], &ptan[256][x+1]);
      vec3f_add(&ttan[x][0], &ptan[x][0], &ptan[x+1][0]);
      vec3f_add(&ttan[x][256], &ptan[x][256], &ptan[x+1][256]);

      vec3f_add(&btan[0][x], &ptan2[0][x], &ptan2[0][x+1]);
      vec3f_add(&btan[256][x], &ptan2[256][x], &ptan2[256][x+1]);
      vec3f_add(&btan[x][0], &ptan2[x][0], &ptan2[x+1][0]);
      vec3f_add(&btan[x][256], &ptan2[x][256], &ptan2[x+1][256]);
   }
   ttan[0][0] = ptan[0][0];
   ttan[0][256] = ptan[0][255];
   ttan[256][0] = ptan[255][0];
   ttan[256][256] = ptan[255][255];

   btan[0][0] = ptan2[0][0];
   btan[0][256] = ptan2[0][255];
   btan[256][0] = ptan2[255][0];
   btan[256][256] = ptan2[255][255];

   for (y=1; y < 256; ++y)
   for (x=1; x < 256; ++x) {
      vec3f p,q;
      vec3f_add(&p, &ptan[y-1][x-1], &ptan[y-1][x]);
      vec3f_add(&q, &ptan[y][x-1], &ptan[y][x]);
      vec3f_add(&ttan[y][x], &p, &q);

      vec3f_add(&p, &ptan2[y-1][x-1], &ptan2[y-1][x]);
      vec3f_add(&q, &ptan2[y][x-1], &ptan2[y][x]);
      vec3f_add(&btan[y][x], &p, &q);
   }

   for (y=0; y <= 256; ++y)
   for (x=0; x <= 256; ++x) {
      vec3f_normeq(&ttan[y][x]);
      vec3f_normeq(&btan[y][x]);
   }
}


void build_map_full(void)
{
   build_map();
   compute_map_tc();
   compute_map_normals();
   compute_map_tangents();
}
