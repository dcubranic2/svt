#ifndef INC_GLALL_H
#define INC_GLALL_H

#ifndef WINGDIAPI
#define CALLBACK    __stdcall
#define WINGDIAPI   __declspec(dllimport)
#define APIENTRY    __stdcall
#endif
#include <stddef.h>

#include <gl/gl.h>
#include <gl/glu.h>
#include "vec3f.h"
#include "glext.h"
#include "glextdef.h"

#endif