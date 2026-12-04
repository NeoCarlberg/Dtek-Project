#ifndef ENTITIES_H
#define ENTITIES_H

#include "graphics.h"

#define FACE_RIGHT 0
#define FACE_DOWN  1
#define FACE_LEFT  2
#define FACE_UP    3

extern const char *frog[16];
extern const char *car[16];
extern const char *frog_dir[4][16];   /* frog rotated, index with FACE_* */

void sprites_init(void);              /* call once at startup */

#endif