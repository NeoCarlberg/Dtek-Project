/* Adam Wahren  moving cars and buses on the road lanes */

#include "graphics.h"
#include "entities.h"
#include "world.h"
#include "vehicles.h"

#define STEP_TICKS   4      /* all vehicles move one tile every 4 ticks */
#define SPAWN_CHANCE 6      /* 1 in 6 per step (lower = more traffic) */

static unsigned char cell[COLS][ROWS];   /* 0 = empty, else vehicle type + 1 */
static signed char   lane_dir[COLS];     /* +1 down, -1 up, 0 = not a road */
static int vticks = 0;

/* empty a lane and give it a random direction if it is a road */
static void lane_setup(int col) {
    for (int row = 0; row < ROWS; row++) cell[col][row] = 0;
    lane_dir[col] = (map[col] == T_ROAD) ? (random(2) ? 1 : -1) : 0;
}

/* move a lane one tile and maybe add a new vehicle at its entry */
static void step_column(int col) {
    int d = lane_dir[col];
    int entry = d > 0 ? 0 : ROWS - 1;

    for (int r = d > 0 ? ROWS - 1 : 0; r != entry; r -= d)   /* shift along */
        cell[col][r] = cell[col][r - d];
    cell[col][entry] = 0;

    if (random(SPAWN_CHANCE) != 0) return;
    if (cell[col][entry + d] || cell[col][entry + 2 * d]) return;   /* keep a gap */

    int t = random(5);
    if (t == 4) {                                 /* bus: front inside, back at entry */
        cell[col][entry + d] = V_BUS_FRONT + 1;
        cell[col][entry]     = V_BUS_BACK + 1;
    } else {
        cell[col][entry] = 1 + t / 2;             /* red or blue */
    }
}

/* draw the vehicle on one tile (the map must already be drawn) */
static void draw_vehicle_at(int col, int row) {
    if (cell[col][row])
        draw_vehicle(cell[col][row] - 1, lane_dir[col], col, row);
}

void vehicles_init(void) {
    vticks = 0;
    for (int col = 0; col < COLS; col++) lane_setup(col);
    for (int i = 0; i < 2 * ROWS; i++)            /* run the lanes to fill the screen */
        for (int col = 0; col < COLS; col++)
            if (lane_dir[col]) step_column(col);
}

/* the world moved one column left: shift lanes and vehicles with it */
void vehicles_scroll(void) {
    for (int col = 0; col < COLS - 1; col++) {
        lane_dir[col] = lane_dir[col + 1];
        for (int row = 0; row < ROWS; row++) cell[col][row] = cell[col + 1][row];
    }
    lane_setup(COLS - 1);
}

/* draw all vehicles (the map must already be drawn) */
void vehicles_draw(void) {
    for (int col = 0; col < COLS; col++)
        for (int row = 0; row < ROWS; row++)
            draw_vehicle_at(col, row);
}

/* every STEP_TICKS: move each road lane, redraw only the tiles that changed */
void vehicles_update(void) {
    if (++vticks % STEP_TICKS != 0) return;

    for (int col = 0; col < COLS; col++) {
        if (!lane_dir[col]) continue;

        unsigned char before[ROWS];               /* the lane before the step */
        for (int row = 0; row < ROWS; row++) before[row] = cell[col][row];

        step_column(col);

        for (int row = 0; row < ROWS; row++)
            if (cell[col][row] != before[row]) {
                draw_map_tile(col, row);
                draw_vehicle_at(col, row);
            }
    }
}

/* 1 if a vehicle is on this tile */
int vehicles_hit(int col, int row) {
    return cell[col][row] != 0;
}