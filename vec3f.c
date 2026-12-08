// $Header$
//
// VECTOR and MATRIX routines

#include <math.h>
#include "vec3f.h"

void vec3f_add(vec3f *d, vec3f *v0, vec3f *v1)
{
   d->x = v0->x + v1->x;
   d->y = v0->y + v1->y;
   d->z = v0->z + v1->z;
}

void vec3f_addeq(vec3f *d, vec3f *v0)
{
   d->x += v0->x;
   d->y += v0->y;
   d->z += v0->z;
}

void vec3f_sub(vec3f *d, vec3f *v0, vec3f *v1)
{
   d->x = v0->x - v1->x;
   d->y = v0->y - v1->y;
   d->z = v0->z - v1->z;
}

void vec3f_scale(vec3f *d, vec3f *v, float scale)
{
   d->x = v->x * scale;
   d->y = v->y * scale;
   d->z = v->z * scale;
}

void vec3f_scaleeq(vec3f *vec, float scale)
{
   vec->x *= scale;
   vec->y *= scale;
   vec->z *= scale;
}

void vec3f_add_scale(vec3f *dest, vec3f *v0, vec3f *v1, float scale)
{
   dest->x = v0->x + v1->x * scale;
   dest->y = v0->y + v1->y * scale;
   dest->z = v0->z + v1->z * scale;
}

void vec3f_addeq_scale(vec3f *dest, vec3f *src, float scale)
{
   dest->x += src->x * scale;
   dest->y += src->y * scale;
   dest->z += src->z * scale;
}

// weight=0 -> a, weight=1 -> b
void vec3f_interpolate(vec3f *dest, vec3f *a, vec3f *b, float weight)
{
   vec3f delta;

   vec3f_sub(&delta, b, a);
   vec3f_add_scale(dest, a, &delta, weight);
}

void vec4f_interpolate(vec4f *dest, vec4f *a, vec4f *b, float weight)
{
   dest->x = a->x + (b->x - a->x) * weight;
   dest->y = a->y + (b->y - a->y) * weight;
   dest->z = a->z + (b->z - a->z) * weight;
   dest->w = a->w + (b->w - a->w) * weight;
}

void vec3f_cross(vec3f *cross, vec3f *v0, vec3f *v1)
{
   cross->x = v0->y * v1->z - v0->z * v1->y;
   cross->y = v0->z * v1->x - v0->x * v1->z;
   cross->z = v0->x * v1->y - v0->y * v1->x; // right hand rule: i x j = k
}

vec3f getNormal(vec3f *verts, int p0, int p1, int p2)
{
   vec3f n,v0,v1;
   vec3f_sub(&v0, verts+p2, verts+p0);
   vec3f_sub(&v1, verts+p1, verts+p0);
   vec3f_cross(&n, &v0, &v1);
   return n;
}

float vec3f_dot(vec3f *v0, vec3f*v1)
{
   return v0->x * v1->x + v0->y*v1->y + v0->z*v1->z;
}

float vec3f_mag2(vec3f *v)
{
   return v->x*v->x + v->y*v->y + v->z*v->z;
}

float vec3f_dist2(vec3f *v0, vec3f *v1)
{
   vec3f d;
   d.x = v0->x - v1->x;
   d.y = v0->y - v1->y;
   d.z = v0->z - v1->z;
   return d.x*d.x + d.y*d.y + d.z*d.z;
}

#pragma warning(disable: 4244)
float vec3f_dist(vec3f *v0, vec3f *v1)
{
   return sqrt(vec3f_dist2(v0,v1));
}

float vec3f_mag(vec3f *v)
{
   return sqrt(vec3f_mag2(v));
}

float vec3f_one_over_mag(vec3f *v)
{
   return 1/sqrt(vec3f_mag2(v));
}

void vec3f_norm(vec3f *dest, vec3f *src)
{
   vec3f_scale(dest, src, vec3f_one_over_mag(src));
}

void vec3f_normeq(vec3f *v)
{
   vec3f_scaleeq(v, vec3f_one_over_mag(v));
}

void mat4_mul(float out[4][4], float mat1[4][4], float mat2[4][4])
{
   int i,j;

   for (j=0; j < 4; ++j)
      for (i=0; i < 4; ++i)
         out[j][i] = mat1[0][i]*mat2[j][0]
                   + mat1[1][i]*mat2[j][1]
                   + mat1[2][i]*mat2[j][2]
                   + mat1[3][i]*mat2[j][3];
}

void vec33_vec3_mul(vec3f *out, vec3f *mat, vec3f *vec)
{
   out->x = mat[0].x * vec->x + mat[0].y * vec->y + mat[0].z * vec->z;
   out->y = mat[1].x * vec->x + mat[1].y * vec->y + mat[1].z * vec->z;
   out->z = mat[2].x * vec->x + mat[2].y * vec->y + mat[2].z * vec->z;
}

void vec33_vec3_muli(vec3f *out, vec3f *mat, vec3f *vec)
{
   out->x = mat[0].x * vec->x + mat[1].x * vec->y + mat[2].x * vec->z;
   out->y = mat[0].y * vec->x + mat[1].y * vec->y + mat[2].y * vec->z;
   out->z = mat[0].z * vec->x + mat[1].z * vec->y + mat[2].z * vec->z;
}


// compute R such that ARx = Bx
// hence AR = B, AtAR = AtB, R = AtB
//
// compute AB a row at a time, using vectors for matrices
//    R00 = A00*B00 + A10*B01 + A20*B02
//    R10 = A00*B10 + A10*B11 + A20*B02
//  R[i]->x = A[0]->x * B[i]->x + A[1]->x * B[i]->y +A[2]->x * B[i]->z