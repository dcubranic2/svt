enum
{
   ZXTEX_rgba8,
   ZXTEX_rgb8,
};
enum
{
   ZXTEX_mipmap_none,
   ZXTEX_mipmap_nearest,
   ZXTEX_mipmap_linear,
};
enum
{
   ZXTEX_nearest,
   ZXTEX_linear,
};

typedef unsigned int uint;
extern uint svt_tex_alloc(int w, int h, int type);
extern void svt_tex_filter(uint tex, int mipmap, int minify, int magnify);

