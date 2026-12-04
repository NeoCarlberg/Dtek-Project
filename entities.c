/* 16x16 sprites */

const char *frog[16] = {
    ".DD.............",
    ".DGDD.........D.",
    "..DGGD.......DGD",
    "....DG.GGG..GGD.",
    ".....GGGGGGGG...",
    "....GGGGLGLGGG..",
    "...GGGGGGGGGWWG.",
    "...GGGGLGLGGXXG.",
    "...GGGGLGLGGXXG.",
    "...GGGGGGGGGWWG.",
    "....GGGGLGLGGG..",
    ".....GGGGGGGG...",
    "....DG.GGG..GGD.",
    "..DGGD.......DGD",
    ".DGDD.........D.",
    ".DD.............",
};

const char *red_car[16] = {
    /* faces right */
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
    /* faces right */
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
    "...YBBYBBYBBY...",
    "...YBBYBBYBBY...",
    "...YYYYYYYYYY...",
    "...YBBYBBYBBY...",
    "...YBBYBBYBBY...",
    "...YYYYYYYYYY...",
    "...YBBYBBYBBY...",
    "...YBBYBBYBBY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YYYYYYYYYY...",
    "...YBBYBBYBBY...",
    "...YBBYBBYBBY...",
    "...YYYYYYYYYY...",
    "...YBBYBBYBBY...",
    "...YBBYBBYBBY...",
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


#include "entities.h"

static char frog_pix[4][16][17];
const char *frog_dir[4][16];
static char veh_pix[V_TYPES][2][2][16][17];     /* [type][up/down][tile][row] */
static const char *veh_spr[V_TYPES][2][2][16];
static const int veh_len[V_TYPES] = { 1, 1, 2 };

static void vehicle_sprites_init(void);

/* build the four rotated frogs from the right-facing original */
void sprites_init(void) {
    for (int r = 0; r < 4; r++)
        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                int sx, sy;
                switch (r) {
                    case 1:  sx = y;      sy = 15 - x; break;   /* down  */
                    case 2:  sx = 15 - x; sy = 15 - y; break;   /* left  */
                    case 3:  sx = 15 - y; sy = x;      break;   /* up    */
                    default: sx = x;      sy = y;      break;   /* right */
                }
                frog_pix[r][y][x] = frog[sy][sx];
            }
            frog_pix[r][y][16] = 0;
            frog_dir[r][y] = frog_pix[r][y];
        }
    vehicle_sprites_init();
}

/* pixel of the up-facing image of a vehicle (y runs over the whole height) */
static char src_pixel(int type, int x, int y) {
    if (type == V_BUS)  return bus_up[y][x];
    if (type == V_BLUE) return blue_car[y][x];
    return red_car[y][x];
}

static void vehicle_sprites_init(void) {
    for (int type = 0; type < V_TYPES; type++)
        for (int d = 0; d < 2; d++)              /* 0 = up, 1 = down */
            for (int t = 0; t < veh_len[type]; t++)
                for (int y = 0; y < 16; y++) {
                    int H = veh_len[type] * 16;
                    int Y = t * 16 + y;
                    for (int x = 0; x < 16; x++)
                        veh_pix[type][d][t][y][x] = d
                            ? src_pixel(type, 15 - x, H - 1 - Y)   /* rotated 180 */
                            : src_pixel(type, x, Y);
                    veh_pix[type][d][t][y][16] = 0;
                    veh_spr[type][d][t][y] = veh_pix[type][d][t][y];
                }
}

int vehicle_len(int type) { return veh_len[type]; }

void draw_vehicle(int type, int dir, int col, int row) {
    int d = dir > 0;                             /* 1 = driving down */
    for (int t = 0; t < veh_len[type]; t++) {
        int r = row + t;
        if (r < 0 || r >= ROWS) continue;        /* partly off-screen */
        draw_sprite(veh_spr[type][d][t], col, r, 0);
    }
}