#ifndef ENTITIES_H
#define ENTITIES_H

#include "graphics.h"

#define FACE_RIGHT 0
#define FACE_DOWN  1
#define FACE_LEFT  2
#define FACE_UP    3

#define V_RED   0
#define V_BLUE  1
#define V_BUS   2
#define V_TYPES 3

extern const char *frog[16];
extern const char *car[16];
extern const char *frog_dir[4][16];   /* frog rotated, index with FACE_* */

int  vehicle_len(int type); /* length in tiles */
void draw_vehicle(int type, int dir, int col, int row);/* dir: +1 down, -1 up; row = top tile */

void sprites_init(void);              /* call once at startup */

#endif