#ifndef VEHICLES_H
#define VEHICLES_H

void vehicles_init(void);     /* after world_generate() */
void vehicles_scroll(void);   /* right after world_scroll() */
void vehicles_draw(void);     /* draw all vehicles (after draw_map) */
void vehicles_update(void);   /* every tick: move, spawn, redraw */
int  vehicles_hit(int col, int row);  /* 1 if a vehicle covers this tile */

#endif