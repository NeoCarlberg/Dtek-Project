/* vehicles.c - moving cars and buses on the road lanes */
#include "graphics.h"
#include "entities.h"
#include "world.h"
#include "vehicles.h"

#define MAX_VEHICLES 48
#define SPAWN_CHANCE 5      /* 1 in 5 per lane step */
#define GAP          2      /* free tiles between vehicles in a lane */

typedef struct { int active, col, row, type; } Vehicle;   /* row = top tile */

static Vehicle veh[MAX_VEHICLES];
static signed char   lane_dir[COLS];     /* +1 = down, -1 = up, 0 = not a road */
static unsigned char lane_speed[COLS];   /* ticks per step (lower = faster) */
static int vticks = 0;

static void lane_setup(int col) {
    if (map[col] == T_ROAD) {
        lane_dir[col] = random(2) ? 1 : -1;
        lane_speed[col] = 2 + random(3);          /* 2..4 ticks per step */
    } else {
        lane_dir[col] = 0;
        lane_speed[col] = 1;
    }
}

static int random_type(void) {
    int r = random(10);
    if (r < 4) return V_RED;
    if (r < 8) return V_BLUE;
    return V_BUS;
}

/* is there room for a vehicle of this length at (col, row)? */
static int can_spawn(int col, int row, int len) {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (!veh[i].active || veh[i].col != col) continue;
        int vlen = vehicle_len(veh[i].type);
        if (row < veh[i].row + vlen + GAP && veh[i].row < row + len + GAP)
            return 0;
    }
    return 1;
}

static void add_vehicle(int col, int row, int type) {
    for (int i = 0; i < MAX_VEHICLES; i++)
        if (!veh[i].active) {
            veh[i].active = 1; veh[i].col = col;
            veh[i].row = row;  veh[i].type = type;
            return;
        }
}

static void erase_vehicle(const Vehicle *v) {
    for (int t = 0; t < vehicle_len(v->type); t++) {
        int r = v->row + t;
        if (r >= 0 && r < ROWS) draw_map_tile(v->col, r);
    }
}

void vehicles_init(void) {
    for (int i = 0; i < MAX_VEHICLES; i++) veh[i].active = 0;
    for (int col = 0; col < COLS; col++) lane_setup(col);

    /* fill the starting screen so it isn't empty */
    for (int col = 0; col < COLS; col++)
        if (lane_dir[col] != 0)
            for (int row = 0; row < ROWS; row++)
                if (random(SPAWN_CHANCE) == 0) {
                    int type = random_type();
                    if (can_spawn(col, row, vehicle_len(type)))
                        add_vehicle(col, row, type);
                }
}

/* the world moved one column left: shift lane data and vehicles with it */
void vehicles_scroll(void) {
    for (int col = 0; col < COLS - 1; col++) {
        lane_dir[col]   = lane_dir[col + 1];
        lane_speed[col] = lane_speed[col + 1];
    }
    lane_setup(COLS - 1);                       /* new column on the right */

    for (int i = 0; i < MAX_VEHICLES; i++)
        if (veh[i].active && --veh[i].col < 0) veh[i].active = 0;
}

void vehicles_draw(void) {
    for (int i = 0; i < MAX_VEHICLES; i++)
        if (veh[i].active)
            draw_vehicle(veh[i].type, lane_dir[veh[i].col], veh[i].col, veh[i].row);
}

void vehicles_update(void) {
    vticks++;

    /* 1. move vehicles whose lane steps this tick */
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (!veh[i].active) continue;
        int col = veh[i].col;
        if (vticks % lane_speed[col] != 0) continue;

        erase_vehicle(&veh[i]);                 /* restore road under old spot */
        veh[i].row += lane_dir[col];

        int len = vehicle_len(veh[i].type);
        if ((lane_dir[col] > 0 && veh[i].row >= ROWS) ||
            (lane_dir[col] < 0 && veh[i].row + len <= 0))
            veh[i].active = 0;                  /* left the screen */
    }

    /* 2. spawn new vehicles just off-screen */
    for (int col = 0; col < COLS; col++) {
        if (lane_dir[col] == 0 || vticks % lane_speed[col] != 0) continue;
        if (random(SPAWN_CHANCE) != 0) continue;
        int type = random_type();
        int len  = vehicle_len(type);
        int row  = lane_dir[col] > 0 ? -len : ROWS;
        if (can_spawn(col, row, len)) add_vehicle(col, row, type);
    }

    /* 3. draw everything in its new place */
    vehicles_draw();
}