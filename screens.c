/* Written by Adam Wahren start, pause and game over screens */
#include "graphics.h"
#include "world.h"
#include "screens.h"

/* Draws the set background and the titel and press start */
void show_start(void) {
    for (int col = 0; col < COLS; col++) {       
        int m = col % 8;
        map[col] = (m == 3 || m >= 6) ? T_ROAD : T_GRASS;
    }
    draw_map();
    draw_label("CROSSY FROG", 30, 4, 0xFF);
    draw_label("PRESS KEY1 TO START", 170, 2, 0xFF);
}

/* draws the pause, pause state is set in main*/
void show_pause(void) {
    draw_label("PAUSED", 102, 4, 0xFF);
}

/* Draws Game over, restart and score */
void show_game_over(int score) {
    char score_text[12] = {0};                          
    int i = 11; 
    if (score == 0) score_text[--i] = '0'; 
    while (score > 0) {
        score_text[--i] = '0' + score % 10;
        score /= 10;
    }
    for (int j = 5; j >= 0; j--) score_text[--i] = "SCORE "[j];

    int y = 80;
    y += draw_label("GAME OVER", y, 4, 0xE0);
    y += draw_label(score_text + i, y, 2, 0xFF);       
    draw_label("PRESS KEY1 TO RESTART", y, 2, 0xFF);
}