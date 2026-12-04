/* Map generation */

#include "world.h"

unsigned char map[COLS];
static unsigned int seed = 1;


const char *grass[16] = {
    "TTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTUTTTTTTTTTTT",
    "TTTTUUTTTTTTTTTT",
    "TTTTTTTTTTTUTTTT",
    "TTTTTTTTTTUUTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTUTTTTTTTTTTTTT",
    "TUUTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTUTTT",
    "TTTTTTTTTTTUUTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTUTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
};

const char *road[16] = {   
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAWWAAAAAAA",
    "AAAAAAAAAAAAAAAA",
    "AAAAAAAAAAAAAAAA",
};

void draw_map_tile(int col, int row) {
    draw_sprite(map[col] == T_ROAD ? road : grass, col, row, 0);
}

void draw_map(void) {
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
            draw_map_tile(col, row);
}


void world_seed(unsigned int s) { seed = s ? s : 1; }

/* simple random number generator (an LCG), returns 0..n-1 */
int random(int n) {
    seed = seed * 1103515245 + 12345;
    return (seed >> 16) % n;
}

static int left_in_run = 0;   /* columns left in this stretch */
static int on_road = 0;       /* is this stretch road or grass? */

unsigned char next_column(void) {
    if (left_in_run == 0) {               /* start a new stretch */
        on_road = !on_road;
        left_in_run = on_road ? 2 + random(3) : 1 + random(2);
    }
    left_in_run--;
    return on_road ? T_ROAD : T_GRASS;
}

void world_generate(void) {
    map[0] = T_GRASS;                     /* safe start */
    map[1] = T_GRASS;
    for (int col = 2; col < COLS; col++)
        map[col] = next_column();
}

void world_scroll(void) {                 /* move the map one column left */
    for (int col = 0; col < COLS - 1; col++)
        map[col] = map[col + 1];
    map[COLS - 1] = next_column();
    draw_map();
}