#include "all.h"
#include "svt_phystex.h"

uint svt_tex_alloc(int w, int h, int type)
{
   uint x;
   glGenTextures(1, &x);
   glBindTexture(GL_TEXTURE_2D, x);
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
   return x;
}

void svt_tex_filter(uint tex, int mipmap, int minify, int magnify)
{
   static int mini[3][2] =
   {
      GL_NEAREST, GL_LINEAR,
      GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST,
      GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR,
   };
   static int magni[2] = { GL_NEAREST, GL_LINEAR };
   glBindTexture(GL_TEXTURE_2D, tex);
   if (mipmap >= 0 && minify >= 0)
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mini[mipmap][minify]);
   if (magnify >= 0)
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magni[magnify]);
}

