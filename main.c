/* main.c - road crossing game for the DTEK-V board
 * Written by Neo Carlberg and Adam Wahren
 * (scrolling and distance scoring written with help from Claude)
 */
#include "graphics.h"
#include "entities.h"
#include "world.h"
#include "vehicles.h"

#define SCROLL_TICKS 20

/* from input.c */
void input_init(void);
int btn_up(void);
int btn_down(void);
int btn_left(void);
int btn_right(void);

/* from score.c */
void show_score(int score);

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
    int px = 1;            /* frog column on screen */
    int py = ROWS / 2;     /* middle row */
    int face = FACE_RIGHT;
    int scrolled = 0;      /* how many columns the world has scrolled */
    int score = 0;
    int best = px;         /* furthest distance reached (scrolled + px) */
    int ticks = 0;
    

    input_init();
    timer_init();
    sprites_init();

    /* wait for the first press and count meanwhile: random seed */
    unsigned int count = 0;
    while (!(btn_up() || btn_down() || btn_left() || btn_right()))
        count++;
    world_seed(count);
    world_generate();
    vehicles_init();
    int was_pressed = 1;   /* the start press shouldn't make the frog hop */

    draw_map();
    vehicles_draw();
    draw_sprite(frog_dir[face], px, py, 0);
    show_score(score);

    while (1) {
        if (!timer_tick()) continue;    /* wait for the next tick */
        
        /* World updates on ticks - Adam*/
        ticks++;
        if (ticks >= SCROLL_TICKS) {
            ticks = 0;
            world_scroll();
            vehicles_scroll();
            scrolled++;
            px--;
            if (px < 0) {
                /* Pushed off edge == GAME OVER*/
                return 0;
                px = 0;
            }
            draw_map();
            vehicles_draw();
            draw_sprite(frog_dir[face], px, py, 0);
        }

        vehicles_update(); 
        
        /* frog moves on input */
        int up = btn_up(), down = btn_down();
        int left = btn_left(), right = btn_right();
        int pressed = up || down || left || right;

        if (pressed && !was_pressed) {  /* one hop per press */
            draw_map_tile(px, py);      /* erase old position */
            if (up)    { face = FACE_UP;    if (py > 0)        py--; }
            if (down)  { face = FACE_DOWN;  if (py < ROWS - 1) py++; }
            if (left)  { face = FACE_LEFT;  if (px > 0)        px--; }
            if (right) { face = FACE_RIGHT; if (px < COLS - 1) px++; }
            draw_sprite(frog_dir[face], px, py, 0);   /* after the scroll redraw */

            int distance = scrolled + px;   /* how far right in the world */
            if (distance > best) {          /* new ground? */
                best = distance;
                score++;
                show_score(score);
            }
        }
        was_pressed = pressed;
    }
}