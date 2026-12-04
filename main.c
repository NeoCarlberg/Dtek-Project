/* main.c - road crossing game for the DTEK-V board
 * Written by Neo Carlberg and Adam Wahren
 */
#include "graphics.h"
#include "entities.h"
#include "world.h"


/* from input.c */
void input_init(void);
int btn_up(void);
int btn_down(void);
int btn_left(void);
int btn_right(void);

volatile int *timer = (volatile int *) 0x04000020;

/* boot.S jumps here on an interrupt. Not used yet. */
void handle_interrupt(unsigned cause) {}


/* ---------- timer ---------- */

void timer_init(void) {
    int period = 2999999;               /* 0.1 s at 30 MHz */
    *(timer + 2) = period & 0xFFFF;     /* period, low 16 bits */
    *(timer + 3) = period >> 16;        /* period, high 16 bits */
    *(timer + 1) = 0x6;                 /* START + CONTINUOUS */
}

int timer_tick(void) {                  /* 1 every 0.1 s, else 0 */
    if (*timer & 1) { *timer = 0; return 1; }
    return 0;
}

/* ---------- game ---------- */

int main(void) {
    int px = 1;          /* left edge */            
    int py = ROWS / 2;   /* middle row */               
    int was_pressed = 0;

    input_init();
    timer_init();

    draw_map();
    draw_sprite(frog, px, py, 0);
    draw_sprite(car, 2, 5, 0); /* TEST CAR*/

    while (1) {
        if (!timer_tick()) continue;    /* wait for the next tick */

        int up = btn_up(), down = btn_down();
        int left = btn_left(), right = btn_right();
        int pressed = up || down || left || right;

        if (pressed && !was_pressed) {  /* one hop per press */
            draw_map_tile(px, py);   /* erase old position */
            if (up && py > 0)           py--;
            if (down && py < ROWS - 1)  py++;
            if (left && px > 0)         px--;
            if (right && px < COLS - 1) px++;
            draw_sprite(frog, px, py, 0);
        }
        was_pressed = pressed;
    }
}