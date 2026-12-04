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

void world_seed(unsigned int s) { seed = s ? s : 1; }

/* simple random number generator (an LCG), returns 0..n-1 */
int random(int n) {
    seed = seed * 1103515245 + 12345;
    return (seed >> 16) % n;
}

void world_generate(void) {
    int col = 0;
    map[col++] = T_GRASS;              /* safe start: columns 0 and 1 */
    map[col++] = T_GRASS;
    while (col < COLS) {
        int n_roads = 2 + random(5);     /* 2-6 roads */
        for (int i = 0; i < n_roads && col < COLS; i++)
            map[col++] = T_ROAD;
        int n_grass = 1 + random(2);     /* 1-2 grass */
        for (int i = 0; i < n_grass && col < COLS; i++)
            map[col++] = T_GRASS;
    }
    map[COLS - 1] = T_GRASS;           /* safe goal on the right */
}