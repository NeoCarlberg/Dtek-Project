/* What world.c offers to the other files */
#ifndef WORLD_H
#define WORLD_H

#include "graphics.h"

#define T_GRASS 0
#define T_ROAD  1

extern unsigned char map[COLS];
extern const char *grass[16];
extern const char *road[16];

int random(int n);

void draw_map_tile(int col, int row);
void draw_map(void);
void world_seed(unsigned int s);
void world_generate(void);
void world_scroll(void);

#endif