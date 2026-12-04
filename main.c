/* main.c - road crossing game for the DTEK-V board
 * Written by Neo Carlberg
 */

#define SCREEN_W 320
#define SCREEN_H 240
#define TILE     16          /* the grid is 20 x 15 squares */
#define COLS     (SCREEN_W / TILE)
#define ROWS     (SCREEN_H / TILE)
#define BLACK    0x00
#define T_GRASS 0
#define T_ROAD  1


/* from input.c */
void input_init(void);
int btn_up(void);
int btn_down(void);
int btn_left(void);
int btn_right(void);

/* from score */
void show_score(int score);

/* from sprites.c */
extern const char *frog[16];
extern const char *car[16];
extern const char *road[16];
extern const char *grass[16];

volatile unsigned char *vga = (volatile unsigned char *) 0x08000000;
volatile int *timer = (volatile int *) 0x04000020;

unsigned char map[COLS] = {
    T_GRASS, T_GRASS, T_ROAD, T_ROAD, T_GRASS, T_GRASS, T_GRASS, T_ROAD,
    T_ROAD,  T_ROAD,  T_GRASS, T_GRASS, T_GRASS, T_ROAD, T_ROAD, T_GRASS,
    T_GRASS, T_GRASS, T_GRASS, T_GRASS,
};

/* boot.S jumps here on an interrupt. Not used yet. */
void handle_interrupt(unsigned cause) {}

/* drawing */

void draw_rect(int x, int y, int w, int h, unsigned char color) {
    for (int row = y; row < y + h; row++)
        for (int col = x; col < x + w; col++)
            vga[row * SCREEN_W + col] = color;
}

void draw_tile(int col, int row, unsigned char color) {
    draw_rect(col * TILE, row * TILE, TILE, TILE, color);
}

/* turn a sprite letter into a VGA color (RRRGGGBB format) */
unsigned char sprite_color(char c) {
    switch (c) {
        case 'G': return 0x1C;   /* green */
        case 'D': return 0x0C;   /* dark green */
        case 'L': return 0x9E;   /* light green */
        case 'W': return 0xFF;   /* white */
        case 'X': return 0x00;   /* black */
        case 'R': return 0xE0;   /* red */
        case 'Y': return 0xFC;   /* yellow */
        case 'B': return 0x13;   /* window glass */
        case 'K': return 0x49;   /* gray */
        case 'T': return 0x14;   /* grass */
        case 'U': return 0x18;   /* light grass */
        case 'A': return 0x25;   /* asphalt */
        default:  return 0x00;     /* '.' = background */
    }
}

/* draw a 16x16 sprite on grid square (col, row); flip = 1 mirrors it */
void draw_sprite(const char *sprite[16], int col, int row, int flip) {
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            char c = sprite[y][flip ? 15 - x : x];
            if (c == '.') continue;
            vga[(row * TILE + y) * SCREEN_W + col * TILE + x] = sprite_color(c);
        }
}

void draw_map_tile(int col, int row) {
    draw_sprite(map[col] == T_ROAD ? road : grass, col, row, 0);
}

void draw_map(void) {
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
            draw_map_tile(col, row);
}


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
    int score = 0;                         /* NEW */
    int best_col = px;   /* furthest column reached so far */

    input_init();
    timer_init();

    draw_map();
    draw_sprite(frog, px, py, 0);
    draw_sprite(car, 2, 5, 0); /* TEST CAR*/
    show_score(score);                     /* NEW: 000000 at start */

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

            if (px > best_col) {           /* NEW: beat the record? */
                best_col = px;
                score++;
                show_score(score);
            }
        }
        was_pressed = pressed;
    }
}