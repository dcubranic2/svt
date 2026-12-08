#ifndef INC_ZX_BITMAP_H
#define INC_ZX_BITMAP_H

typedef struct
{
   int w,h;
   int stride_in_bytes;
   int channels;
   uint8 *pixels;
   int premul;
} pgen_bitmap;

typedef struct
{
   Bool opaque;
   int offx, offy;
   pgen_bitmap bm;
} pgen_bitmap_opt_item;

#define MAX_OPT 5
typedef struct
{
   int num_bitmaps;
   pgen_bitmap_opt_item items[MAX_OPT];
} pgen_bitmap_optimized;

extern pgen_bitmap pgen_bitmap_load(char *filename, int comp);
extern pgen_bitmap pgen_bitmap_make4(int w, int h, uint8 *data, int stride);
extern pgen_bitmap pgen_bitmap_make1(int w, int h, uint8 *data, int stride);
extern pgen_bitmap pgen_bitmap_alloc4(int w, int h);
extern pgen_bitmap pgen_bitmap_alloc1(int w, int h);
extern pgen_bitmap pgen_bitmap_mipmap(pgen_bitmap src);
extern pgen_bitmap pgen_bitmap_mipmap_arbitrary(pgen_bitmap src);
extern pgen_bitmap pgen_bitmap_mipmap_arbitrary1(pgen_bitmap src);
extern pgen_bitmap pgen_bitmap_subregion(pgen_bitmap *b, int x, int y, int w, int h);
extern void     pgen_bitmap_premultiply(pgen_bitmap *image, pgen_bitmap *alpha);
extern void     pgen_bitmap_overlay(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw);
extern void     pgen_bitmap_overlay_dark(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw);
extern void     pgen_bitmap_overlay_a(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw, pgen_bitmap *src_alpha);
extern void     pgen_bitmap_overlay_a_const(pgen_bitmap *dest, int x, int y, unsigned char *src, pgen_bitmap *src_alpha);
extern void     pgen_bitmap_replace(pgen_bitmap *dest, int x, int y, pgen_bitmap *src_raw);
extern void     pgen_bitmap_set_pixel(pgen_bitmap *dest, int x, int y, uint8 *data);
extern void     pgen_bitmap_set_pixel4(pgen_bitmap *dest, int x, int y, int r, int g, int b, int a);

extern pgen_bitmap_optimized pgen_bitmap_optimize(pgen_bitmap *src);
extern pgen_bitmap_overlay_opt(pgen_bitmap *dest, int x, int y, pgen_bitmap_optimized *src);

#endif
