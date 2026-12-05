#ifndef ENTITIES_H
#define ENTITIES_H

#define FACE_RIGHT 0
#define FACE_DOWN  1
#define FACE_LEFT  2
#define FACE_UP    3

#define V_RED        0
#define V_BLUE       1
#define V_BUS_FRONT  2
#define V_BUS_BACK   3
#define V_TYPES      4

extern const char *frog[16];
extern const char *frog_dir[4][16];   /* frog rotated, index with FACE_* */
extern const char *red_car[16];
extern const char *blue_car[16];

void sprites_init(void); 
void vehicle_sprites_init(void);          
void draw_vehicle(int type, int dir, int col, int row);  /* dir: +1 down, -1 up */

#endif