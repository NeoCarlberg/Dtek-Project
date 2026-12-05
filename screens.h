/* Adam Wahren */
#ifndef SCREENS_H
#define SCREENS_H

void show_start(void);
void show_pause(void);
void show_game_over(int score);   /* call redraw_all() first so the map is behind it */

#endif