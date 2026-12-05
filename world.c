/* Neo Carlberg Map generation */

#include "world.h"

unsigned char map[COLS];
static unsigned int seed = 1;


const char *grass[16] = {
    "TTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTLTTTTTTTTTTT",
    "TTTLTTTTTLTTTTTT",
    "TTTTTTTTTTTLTTTT",
    "TTLLTTTTTTLTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTT",
    "TTLTTTTTTTTLLTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTLTLTTTTTTTTT",
    "TTTTTTTTTTTTLTTT",
    "TTTLTTLTTTTLLTTT",
    "TTTTTTTTTTTTTTTT",
    "TTTTLTTTTTTTTTTT",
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

/* Draws a single sprite as a tile of the map  */
void draw_map_tile(int col, int row) {
    draw_sprite(map[col] == T_ROAD ? road : grass, col, row, 0);
}

/* Draws the map from sprites */
void draw_map(void) {
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
            draw_map_tile(col, row);
}

/* random int for map generator using seed */
static unsigned int seed = 1;

void world_seed(unsigned int s) { seed = s ? s : 1; }

int random(int n) {
    seed = seed * 1103515245 + 12345;
    return (seed >> 16) % n;
}

/* Decides the next column, roads min 2 wide, grass max 2 wide,
 checks the column two back*/
static unsigned char next_column(int before) {
    if (before == T_GRASS) return T_ROAD;
    return random(2) ? T_ROAD : T_GRASS;
}


/* Generates world, 3 safe grass columns to start */
void world_generate(void) {
    for (int col = 0; col < 3; col++)
        map[col] = T_GRASS;
    for (int col = 3; col < COLS; col++)
        map[col] = next_column(map[col - 2]);
}

/* Moves the map one column*/
void world_scroll(void) {              
    for (int col = 0; col < COLS - 1; col++)
        map[col] = map[col + 1];
    map[COLS - 1] = next_column();
}