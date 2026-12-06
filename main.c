/* main.c - road crossing game for the DTEK-V board
 * Written by Neo Carlberg and Adam Wahren
 */
#include "graphics.h"
#include "entities.h"
#include "world.h"
#include "vehicles.h"
#include "screens.h"

#define SCROLL_TICKS 10      /* the world scrolls one column every 10 ticks (1 s) */

/* from input.c */
void input_init(void);
int btn_up(void);
int btn_down(void);
int btn_left(void);
int btn_right(void);
int btn_restart(void);    

/* from score.c */
void show_score(int score);

/* boot.S jumps here on an interrupt. 
 * Not used: the game polls the timer. 
 */
void handle_interrupt(unsigned cause) {}

/* timer */

volatile int *timer = (volatile int *) 0x04000020;

void timer_init(void) {
    int period = 2999999;               /* 0.1 s at 30Mhz*/
    *(timer + 2) = period & 0xFFFF;     /* period, low 16 bits */
    *(timer + 3) = period >> 16;        /* period, high 16 bits */
    *(timer + 1) = 0x6;                 /* start + continous activate */
}

int timer_tick(void) {                  /* 1 every 0.1 s, else 0 */
    if (*timer & 1) { *timer = 0; return 1; }
    return 0;
}

/* input */

static int read_dir(void) {
    if (btn_up())    return FACE_UP;
    if (btn_down())  return FACE_DOWN;
    if (btn_left())  return FACE_LEFT;
    if (btn_right()) return FACE_RIGHT;
    return -1;
}

/* game */

/* game states for KEY1 */
enum { STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_GAME_OVER };
static int state = STATE_MENU;

/* game variables, shared by the functions below */
static int px, py, face, scrolled, score, best, ticks;
static int queued = -1;      /* jumps waiting for the next tick, -1 = none */
static int started = 0;      /* 1 after the first hop, then the world starts scrolling */
static int released = 2;     /* ticks in a row with no direction button held (debouncer) */

/* draws map, vehicles and frog */
static void redraw_all(void) {
    draw_map();
    vehicles_draw();
    draw_sprite(frog_dir[face], px, py, 0);
}

/* set up a fresh game and draw the first frame 
 * resets frog position, scroll, score and inputs 
 * genereates world, initialises vehicles and draws everything 
 * start score on displays and changes state to playing.
*/
static void start_game(unsigned int seed) {
    px = 1;  py = ROWS / 2;  face = FACE_RIGHT;
    scrolled = 0;  score = 0;  best = px;  ticks = 0;
    queued = -1; 
    started = 0;                         

    world_seed(seed);
    world_generate();
    vehicles_init();
    redraw_all();
    show_score(score);
    state = STATE_PLAYING;
}

/* one tick of gameplay */
static void update_playing(void) {
    if (started) ticks++;                              
    if (ticks >= SCROLL_TICKS) {
        ticks = 0;
        world_scroll();
        vehicles_scroll();
        scrolled++;
        px--;
        if (px < 0) { px = 0; state = STATE_GAME_OVER; }   /* pushed off the screen */
        draw_map();
        vehicles_draw();
    }

    vehicles_update();

    /* Handels frog jumps and face direction*/
    if (queued >= 0) {                                    
        draw_map_tile(px, py);
        face = queued;
        queued = -1;
        started = 1;
        if      (face == FACE_UP    && py > 0)        py--;
        else if (face == FACE_DOWN  && py < ROWS - 1) py++;
        else if (face == FACE_LEFT  && px > 0)        px--;
        else if (face == FACE_RIGHT && px < COLS - 1) px++;

        /* checks how far right the frog has come to count score correctly */
        int distance = scrolled + px;   
        if (distance > best) { best = distance; score++; show_score(score); }
    }

    draw_sprite(frog_dir[face], px, py, 0);                /* frog on top of other sprites every tick */
    if (vehicles_hit(px, py)) state = STATE_GAME_OVER;     /* collision with vehicles */
}

int main(void) {
    input_init();
    timer_init();
    sprites_init();
    vehicle_sprites_init();

     /* free-running counter, used as random seed */
    unsigned int spin = 0;      
    int key_prev = 0;

    show_start();

    while (1) {
        spin++;

        int key = btn_restart();
        int key_edge = key && !key_prev; /* KEY1 just went down */
        key_prev = key;

        int dir = read_dir(); 

        switch (state) {
        case STATE_MENU:
            if (key_edge) start_game(spin);
            break;

        case STATE_PLAYING:
            /* debouncer a press only counts after 2 ticks with all buttons released,
               so no double jumps */
            if (dir >= 0 && released >= 2 && queued < 0) {
                queued = dir;                              /* save the press for the next tick */
                released = 0;
            }
            if (key_edge) { show_pause(); state = STATE_PAUSED; break; }
            if (timer_tick()) {
                if (dir < 0) released++; else released = 0;
                update_playing();
                if (state == STATE_GAME_OVER) { redraw_all(); show_game_over(score); }
            }
            break;

        case STATE_PAUSED:
            if (key_edge) { redraw_all(); state = STATE_PLAYING; }
            break;

        case STATE_GAME_OVER:
            if (key_edge) start_game(spin);
            break;
        }
    }
}