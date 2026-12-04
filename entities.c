/* 16x16 top-view sprites, one letter per pixel
 *
 * Letters: G green, D dark green, L light green, W white, X black,
 *          R red, Y yellow, B window glass, K gray, . background
 */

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

const char *car[16] = {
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

#include "entities.h"

/* ... frog[16] and car[16] pixel arrays stay here ... */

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