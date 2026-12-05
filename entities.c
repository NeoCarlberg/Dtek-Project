#include "entities.h"
#include "graphics.h"

const char *frog[16] = {          
    "...D.D.......D..",
    "....D.......D.D.",
    "...DDD.......D..",
    "..DDDGGGGG.DDDD.",
    ".DDDGGDGGGGDDDD.",
    "DDDGGGDDGGGGDYGG",
    "DDGGGDGGDDDGGGGG",
    "GGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGG",
    "DDGGGDGGDDDGGGGG",
    "DDDGGGDDGGGGDYGG",
    ".DDDGGDGGGGDDDD.",
    "..DDDGGGGG.DDDD.",
    "...DDD.......D..",
    "....D.......D.D.",
    "...D.D.......D..",
};

const char *red_car[16] = {
    "....RYRRRRYR....",
    "...RRRRRRRRRR...",
    "...RRRBBBBRRR...",
    "..KRRBBBBBBRRK..",
    "..KRRBBBBBBRRK..",
    "..KRRRRRRRRRRK..",
    "...RRRRRRRRRR...",
    "...RRRRRRRRRR...",
    "...RRRRRRRRRR...",
    "...RRRRRRRRRR...",
    "...RRRRRRRRRR...",
    "..KRRRRRRRRRRK..",
    "..KRRBBBBBBRRK..",
    "..KRRRRRRRRRRK..",
    "...RRRRRRRRRR...",
    "....RRRRRRRR....",
};

const char *blue_car[16] = {
    "....NYNNNNYN....",
    "...NNNNNNNNNN...",
    "...NNNBBBBNNN...",
    "..KNNBBBBBBNNK..",
    "..KNNBBBBBBNNK..",
    "..KNNNNNNNNNNK..",
    "...NNNNNNNNNN...",
    "...NNNNNNNNNN...",
    "...NNNNNNNNNN...",
    "...NNNNNNNNNN...",
    "...NNNNNNNNNN...",
    "..KNNNNNNNNNNK..",
    "..KNNBBBBBBNNK..",
    "..KNNNNNNNNNNK..",
    "...NNNNNNNNNN...",
    "....NNNNNNNN....",
};

static const char *bus_up[32] = {
    "....WYYYYYYW....",
    "...YYYYYYYYYY...",
    "...YBBBBBBBBY...",
    "..KYBBBBBBBBYK..",
    "..KYYYYYYYYYYK..",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "..KYYYYYYYYYYK..",
    "..KYYYYYYYYYYK..",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...RYYYYYYYYR...",
    "....YYYYYYYY....",
};

/* copy a 16x16 sprite into dst, rotated r quarter-turns clockwise (0..3) */
static void rotate(char dst[16][17], const char *rows[16], const char *src[16], int r) {
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int sx, sy;
            switch (r) {
                case 1:  sx = y;      sy = 15 - x; break;
                case 2:  sx = 15 - x; sy = 15 - y; break;
                case 3:  sx = 15 - y; sy = x;      break;
                default: sx = x;      sy = y;      break;
            }
            dst[y][x] = src[sy][sx];
        }
        dst[y][16] = 0;
        rows[y] = dst[y];
    }
}

/* ---------- frog: 4 directions ---------- */

static char frog_pix[4][16][17];
const char *frog_dir[4][16];

void sprites_init(void) {
    for (int r = 0; r < 4; r++)
        rotate(frog_pix[r], frog_dir[r], frog, r);
}

/* ---------- vehicles: up and down versions of each tile ---------- */

static char veh_pix[V_TYPES][2][16][17];
static const char *veh_spr[V_TYPES][2][16];

/* up-facing 16x16 source for each vehicle type (the bus is 2 tiles in one array) */
static const char **veh_src[V_TYPES] = {
    [V_RED]       = red_car,
    [V_BLUE]      = blue_car,
    [V_BUS_FRONT] = bus_up,
    [V_BUS_BACK]  = bus_up + 16,
};

void vehicle_sprites_init(void) {
    for (int type = 0; type < V_TYPES; type++)
        for (int d = 0; d < 2; d++)                      /* 0 = up, 1 = down (rotated 180) */
            rotate(veh_pix[type][d], veh_spr[type][d], veh_src[type], d * 2);
}

void draw_vehicle(int type, int dir, int col, int row) {
    draw_sprite(veh_spr[type][dir > 0], col, row, 0);
}