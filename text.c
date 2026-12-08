// manage fonts

#include "all.h"
#include "pgen_bitmap.h"

#define skipbit() \
   if ((buffer >>= 1), (--bits_left == 0)) { buffer=*decode++; bits_left = 32; } else
int grDecompressFont(uint32 *decode, pgen_bitmap *chars, int num)
{
   int i,j;
   int start = (decode[0] >>  0) & 0xff;
   int count = (decode[0] >>  8) & 0xff;
   int h     = (decode[0] >> 16) & 0xff;
   int bits_left;
   int buffer;
   int effective_count;

   if (count > num-1)
      effective_count = num-1;
   else
      effective_count = count;

   ++decode;
   for (i=0; i < effective_count; ++i) {
      int w = (decode[i >> 2] >> ((i & 3) << 3)) & 0xff;
      chars[i+1] = pgen_bitmap_alloc1(w,h);
   }
   decode += (count + 3) >> 2;

   chars[0].w = start;
   chars[0].h = count;
   chars[0].stride_in_bytes = 0;
   chars[0].pixels = NULL;
   ++chars;
   
   buffer = *decode++;
   bits_left = 32;
   while (--num >= 0) {
      uint8 *c = chars->pixels;
      for (j=0; j < chars->h; ++j) {
         int z = buffer & 1;
         skipbit();
         if (!z) {
            for (i=0; i < chars->w; ++i)
               *c++ = 0;
         } else {
            for (i=0; i < chars->w; ++i) {
               z = buffer & 1;
               skipbit();
               if (!z)
                  *c++ = 0;
               else {
                  int n=0;
                  n += n + (buffer & 1); skipbit();
                  n += n + (buffer & 1); skipbit();
                  n += n + (buffer & 1); skipbit();
                  n += 1;
                  // n = 0..8 => 0..255
                  *c++ = (255*n)>>3;
               }
            }
         }
      }
      ++chars;      
   }
   
   return count+1;   
}

#define MAX_FONTS   32
pgen_bitmap *fonts[MAX_FONTS][128];
pgen_bitmap chars[256];

pgen_bitmap *get_char(int slot, int ch)
{
   return fonts[slot][ch];
}

void load_font(int slot, unsigned int *font_data)
{
   int i;
   grDecompressFont(font_data, chars, 96);
   for (i=0; i < chars[0].h; ++i) {
      pgen_bitmap *mipmaps = NULL;
      stb_arr_push(mipmaps, chars[i+1]);
      while (stb_arr_last(mipmaps).w > 1 || stb_arr_last(mipmaps).h > 1) {
         pgen_bitmap b = pgen_bitmap_mipmap_arbitrary1(stb_arr_last(mipmaps));
         stb_arr_push(mipmaps, b);
      }
      fonts[slot][chars[0].w + i] = mipmaps;
   }
}

unsigned int font_16Tim[];
unsigned int font_20Tim[];
unsigned int font_30Tim[];
unsigned int font_36Tim[];
unsigned int font_40Tim[];
unsigned int font_44Tim[];
unsigned int font_50Tim[];
unsigned int font_56Tim[];
unsigned int font_60Tim[];
unsigned int font_68Tim[];
unsigned int font_64Tim[];

unsigned int font_10Con[];
unsigned int font_16Con[];
unsigned int font_20Con[];
unsigned int font_24Con[];
unsigned int font_30Con[];
unsigned int font_36Con[];
unsigned int font_40Con[];
unsigned int font_48Con[];

void init_fonts(void)
{
   load_font(2, font_20Tim);
   load_font(3, font_30Tim);
   load_font(4, font_36Tim);
   load_font(5, font_40Tim);
   load_font(6, font_44Tim);
   load_font(7, font_50Tim);
   load_font(8, font_68Tim);

   load_font(19, font_10Con);
   load_font(20, font_16Con);
   load_font(21, font_20Con);
   load_font(22, font_24Con);
   load_font(23, font_30Con);
   load_font(24, font_36Con);
   load_font(25, font_40Con);
   load_font(26, font_48Con);
}