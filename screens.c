/* screens.c - start, pause and game over screens */
#include "graphics.h"
#include "world.h"
#include "screens.h"

void show_start(void) {
    for (int col = 0; col < COLS; col++) {       /* 3 grass, 1 road, 2 grass, 2 roads */
        int m = col % 8;
        map[col] = (m == 3 || m >= 6) ? T_ROAD : T_GRASS;
    }
    draw_map();
    draw_label("CROSSY FROG", 30, 4, 0xFF);
    draw_label("PRESS KEY1 TO START", 170, 2, 0xFF);
}

void show_pause(void) {
    draw_label("PAUSED", 102, 4, 0xFF);
}

void show_game_over(int score) {
    char buf[16] = "SCORE ";
    int n = 6, k = 0, v = score;
    char tmp[8];
    if (v == 0) tmp[k++] = '0';
    while (v > 0) { tmp[k++] = '0' + v % 10; v /= 10; }
    while (k > 0) buf[n++] = tmp[--k];
    buf[n] = 0;

    int y = 80;
    y += draw_label("GAME OVER", y, 4, 0xE0);
    y += draw_label(buf, y, 2, 0xFF);
    draw_label("PRESS KEY1 TO RESTART", y, 2, 0xFF);
}