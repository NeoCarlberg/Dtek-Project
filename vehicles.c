/* vehicles.c - moving cars and buses on the road lanes (grid based) */
#include "graphics.h"
#include "entities.h"
#include "world.h"
#include "vehicles.h"

#define STEP_TICKS   4      /* all vehicles move one tile every 4 ticks */
#define SPAWN_CHANCE 6      /* 1 in 7 per step (lower = more traffic) */

static unsigned char cell[COLS][ROWS];   /* 0 = empty, else vehicle type + 1 */
static unsigned char pending[COLS];      /* back half of a bus, placed next step */
static signed char   lane_dir[COLS];     /* +1 down, -1 up, 0 = not a road */
static int vticks = 0;

static void lane_setup(int col) {
    for (int row = 0; row < ROWS; row++) cell[col][row] = 0;
    pending[col] = 0;
    lane_dir[col] = (map[col] == T_ROAD) ? (random(2) ? 1 : -1) : 0;
}

/* move a lane one tile and maybe add a new vehicle at its entry */
static void step_column(int col) {
    int d = lane_dir[col];
    int entry = d > 0 ? 0 : ROWS - 1;

    for (int i = 0; i < ROWS - 1; i++) {          /* shift everything along */
        int to = d > 0 ? ROWS - 1 - i : i;
        cell[col][to] = cell[col][to - d];
    }
    cell[col][entry] = 0;

    if (pending[col]) {                           /* second half of a bus */
        cell[col][entry] = pending[col];
        pending[col] = 0;
    } else if (random(SPAWN_CHANCE) == 0 &&
               !cell[col][entry + d] && !cell[col][entry + 2 * d]) {
        int t = random(5);
        if (t == 4) {                             /* bus: front now, back next step */
            cell[col][entry] = V_BUS_FRONT + 1;
            pending[col]     = V_BUS_BACK + 1;
        } else {
            cell[col][entry] = 1 + t / 2;         /* red or blue */
        }
    }
}

void vehicles_init(void) {
    vticks = 0;
    for (int col = 0; col < COLS; col++) lane_setup(col);
    for (int i = 0; i < 2 * ROWS; i++)            /* run the lanes to fill the screen */
        for (int col = 0; col < COLS; col++)
            if (lane_dir[col] != 0) step_column(col);
}

/* the world moved one column left: shift lanes and vehicles with it */
void vehicles_scroll(void) {
    for (int col = 0; col < COLS - 1; col++) {
        lane_dir[col] = lane_dir[col + 1];
        pending[col]  = pending[col + 1];
        for (int row = 0; row < ROWS; row++) cell[col][row] = cell[col + 1][row];
    }
    lane_setup(COLS - 1);
}

void vehicles_draw(void) {
    for (int col = 0; col < COLS; col++)
        for (int row = 0; row < ROWS; row++)
            if (cell[col][row])
                draw_vehicle(cell[col][row] - 1, lane_dir[col], col, row);
}

void vehicles_update(void) {
    if (++vticks % STEP_TICKS != 0) return;
    for (int col = 0; col < COLS; col++) {
        if (lane_dir[col] == 0) continue;

        unsigned char before[ROWS];               /* the lane before the step */
        for (int row = 0; row < ROWS; row++) before[row] = cell[col][row];

        step_column(col);

        for (int row = 0; row < ROWS; row++) {
            if (cell[col][row] == before[row]) continue;   /* unchanged: skip */
            draw_map_tile(col, row);
            if (cell[col][row])
                draw_vehicle(cell[col][row] - 1, lane_dir[col], col, row);
        }
    }
}

int vehicles_hit(int col, int row) {
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) return 0;
    return cell[col][row] != 0;
}