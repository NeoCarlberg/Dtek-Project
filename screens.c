/* Adam Wahren start, pause and game over screens */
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
    char buf[12] = {0};                          /* "SCORE " + up to 5 digits */
    int i = 11;                                  /* buf[11] is the end marker */
    do { buf[--i] = '0' + score % 10; score /= 10; } while (score);
    for (int j = 5; j >= 0; j--) buf[--i] = "SCORE "[j];

    int y = 80;
    y += draw_label("GAME OVER", y, 4, 0xE0);
    y += draw_label(buf + i, y, 2, 0xFF);        /* text starts at buf[i] */
    draw_label("PRESS KEY1 TO RESTART", y, 2, 0xFF);
}