#ifndef INC_ALL_H
#define INC_ALL_H

#pragma warning(disable: 4305)
#pragma warning(disable: 4244)

#include "stb.h"
#include <assert.h>

typedef int Bool;
#define True 1
#define False 0

extern void fatal_error(char *s, char *file, int line);
#define fatal(str) fatal_error(str, __FILE__, __LINE__)

extern void svtdbg(char *s);

#include "glall.h"

#endif
