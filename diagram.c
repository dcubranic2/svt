// draw diagram overlays (anti-aliased lines)

#include "all.h"
#include "pgen_bitmap.h"
#include "stb_image.h"
#include "prof.h"
#include "stb_gl.h"
#include "stb_wingraph.h"

extern pgen_bitmap *get_char(int slot, int ch);


#define CIRCLE_SEGS 30
 
static int x_off,y_off;
static void wcircle(int x0, int y0, int r, int w)
{
   int i=0;
   int segs;
   x0 += x_off;
   y0 += y_off;
   if (r < 10) segs = 10;
   else if (r < 20) segs = 15;
   else if (r < 30) segs = 20;
   else if (r < 50) segs = 25;
   else if (r < 100) segs = 30;
   else segs = 40;

   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   glEnable(GL_LINE_SMOOTH);
   glEnable(GL_BLEND);
   glLineWidth(w);
   glBegin(GL_LINE_LOOP);
   for (i=0; i < segs; ++i) {
      float p = i * 2 * 3.141592f / segs;
      glVertex2f(x0 + r*cos(p), y0 + r*sin(p));
   }
   glEnd();
   glDisable(GL_LINE_SMOOTH);
   glDisable(GL_BLEND);
}

static void wbox(int x0, int y0, int x1, int y1, int w)
{
   x0 += x_off;
   x1 += x_off;
   y0 += y_off;
   y1 += y_off;
   glLineWidth(w);
   glBegin(GL_LINE_LOOP);
      glVertex2i(x0,y0);
      glVertex2i(x0,y1);
      glVertex2i(x1,y1);
      glVertex2i(x1,y0);
   glEnd();
}

int box_width;
static void box(int x0, int y0, int x1, int y1)
{
   wbox(x0,y0,x1,y1, box_width);
}
static void sbox(int x0, int y0, int x1, int y1)
{
   x0 += x_off;
   x1 += x_off;
   y0 += y_off;
   y1 += y_off;
   glBegin(GL_POLYGON);
      glVertex2i(x0,y0);
      glVertex2i(x0,y1);
      glVertex2i(x1,y1);
      glVertex2i(x1,y0);
   glEnd();
}

static void boxWH(int x0, int y0, int w, int h)
{
   box(x0,y0,x0+w,y0+h);
}

static void wline(int x0, int y0, int x1, int y1, int w)
{
   x0 += x_off;
   x1 += x_off;
   y0 += y_off;
   y1 += y_off;
   glLineWidth(w);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   glEnable(GL_LINE_SMOOTH);
   glEnable(GL_BLEND);
   glBegin(GL_LINES);
      glVertex2i(x0,y0);
      glVertex2i(x1,y1);
   glEnd();
   glDisable(GL_LINE_SMOOTH);
   glDisable(GL_BLEND);
}

static void grabber(int x0, int x1, int y1)
{
   int w = 3;
   int y0 = y1 - 10;
   x0 += x_off;
   x1 += x_off;
   y0 += y_off;
   y1 += y_off;
   glLineWidth(w);
   glBegin(GL_LINE_STRIP);
      glVertex2i(x0,y0);
      glVertex2i(x0,y1);
      glVertex2i(x1,y1);
      glVertex2i(x1,y0);
   glEnd();
}

static void label(int x0, int x1, int y1)
{
   int w = 3;
   int y0 = y1 - 10;
   x0 += x_off;
   x1 += x_off;
   y0 += y_off;
   y1 += y_off;
   glLineWidth(w);
   glBegin(GL_LINE_STRIP);
      glVertex2i(x0,y0);
      glVertex2i(x0,y1);
      glVertex2i(x1,y1);
      glVertex2i(x1,y0);
   glEnd();
   glBegin(GL_LINES);
      glVertex2i((x0+x1)/2,y1);
      glVertex2i((x0+x1)/2,y1+10);
   glEnd();
}

static int jval,ival;
static int font;
void parse(char *t)
{
   int p0,p1,p2,p3;
   if (sscanf(t,"text %d,%d", &p0,&p1) == 2) {
      //char *s = get_string(t);
      //text(p0,p1, s, font);
   } else if (sscanf(t,"textr %d,%d", &p0,&p1) == 2) {
      //char *s = get_string(t);
      //textr(p0,p1, s, font);
   } else if (sscanf(t,"textc %d,%d", &p0,&p1) == 2) {
      //char *s = get_string(t);
      //textc(p0,p1, s, font);
   }
   else if (sscanf(t, "grid %d,%d,%d,%d", &p0,&p1,&p2,&p3) == 4) {
      t = strchr(t, '|');
      if (t == 0) {
         //text(0,0,"[ERROR]", font);
      } else {
         int i,j;
         t = stb_skipwhite(t+1);
         for (j=0; j < p1; ++j) {
            jval = j;
            for (i=0; i < p0; ++i) {
               ival = i;
               parse(t);
               x_off += p2;
            }
            x_off -= p2 * p0;
            y_off += p3;
         }
         y_off -= p3 * p1;
      }
   }
   else if (sscanf(t,"jval %d,%d", &p0,&p1)==2) {
      //char text[20];
      //sprintf(text, "%d", jval);
      //textr(p0,p1,text,font);
   } else if (sscanf(t,"ival %d,%d", &p0,&p1)==2) {
      //char text[20];
      //sprintf(text, "%d", ival);
      //textr(p0,p1,text,font);
   }
   else if (sscanf(t,"grabber %d,%d,%d", &p0,&p1,&p2)==3) { grabber(p0,p1,p2); }
   else if (sscanf(t,"label %d,%d,%d", &p0,&p1,&p2)==3) { label(p0,p1,p2); }
   else if (sscanf(t,"box %d,%d,%d,%d", &p0,&p1,&p2,&p3)==4) { box(p0,p1,p2,p3); }
   else if (sscanf(t,"sbox %d,%d,%d,%d", &p0,&p1,&p2,&p3)==4) { sbox(p0,p1,p2,p3); }
   else if (sscanf(t,"disk %d,%d,%d", &p0,&p1,&p2)==3) { wcircle(p0,p1,p2,box_width); }
   else if (sscanf(t,"grey %d", &p0) == 1) { glColor3ub(p0,p0,p0); }
   else if (sscanf(t,"xbase %d", &p0) == 1) { x_off  = p0; }
   else if (sscanf(t,"ybase %d", &p0) == 1) { y_off  = p0; }
   else if (sscanf(t,"xoff %d" , &p0) == 1) { x_off += p0; }
   else if (sscanf(t,"yoff %d" , &p0) == 1) { y_off += p0; }                                             
   else if (sscanf(t,"font %d" , &p0) == 1) { font   = p0; }
   else if (sscanf(t,"width %d", &p0) == 1) { box_width = p0; }
   else if (sscanf(t,"line %d,%d,%d,%d" , &p0,&p1,&p2,&p3)==4) { wline(p0,p1,p2,p3,box_width); }
}

void draw_diagram(int n)
{
   char filename[512];
   char **f;
   int i,len;
   
   // center along x, below title
   font = 6;
   box_width = 3;
   x_off = 512;
   y_off = 200;

   sprintf(filename, "data/diagram_%02d.txt", n);
   f = stb_stringfile(filename, &len);
   if (f == NULL) return;

   glColor3f(0,0,0);
   for (i=0; i < len; ++i) {
      if (f[i][0] != '#' && f[i][0]) {
         parse(f[i]);
      }
   }
   free(f);
}
