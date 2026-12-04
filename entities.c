#include "entities.h"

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

static char frog_pix[4][16][17];
const char *frog_dir[4][16];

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
}



static char veh_pix[V_TYPES][2][16][17];
static const char *veh_spr[V_TYPES][2][16];


/* pixel of the up-facing 16x16 tile of a vehicle type */
static char tile_pixel(int type, int y, int x) {
    char c;
    if (type == V_BUS_FRONT)     c = bus_up[y][x];
    else if (type == V_BUS_BACK) c = bus_up[16 + y][x];
    else                         c = car[y][x];
    if (type == V_BLUE && c == 'R') c = 'N';     /* blue body */
    return c;
}

 void vehicle_sprites_init(void) {
    for (int type = 0; type < V_TYPES; type++)
        for (int d = 0; d < 2; d++)
            for (int y = 0; y < 16; y++) {
                for (int x = 0; x < 16; x++)
                    veh_pix[type][d][y][x] = d ? tile_pixel(type, 15 - y, 15 - x)  /* down = rotated 180 */
                                               : tile_pixel(type, y, x);
                veh_pix[type][d][y][16] = 0;
                veh_spr[type][d][y] = veh_pix[type][d][y];
            }
}

void draw_vehicle(int type, int dir, int col, int row) {
    draw_sprite(veh_spr[type][dir > 0], col, row, 0);
}