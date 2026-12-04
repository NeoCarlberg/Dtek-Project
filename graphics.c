#include "graphics.h"

static volatile unsigned char *vga = (volatile unsigned char *) 0x08000000;

/* turn a sprite letter into a VGA color (RRRGGGBB format) */
static unsigned char sprite_color(char c) {
    switch (c) {
        case 'G': return 0x1C;   /* green */
        case 'D': return 0x0C;   /* dark green */
        case 'L': return 0x9E;   /* light green */
        case 'W': return 0xFF;   /* white */
        case 'X': return 0x00;   /* black */
        case 'R': return 0xE0;   /* red */
        case 'N': return 0x03;   /* blue */
        case 'Y': return 0xFC;   /* yellow */
        case 'B': return 0x13;   /* window glass */
        case 'K': return 0x49;   /* gray */
        case 'T': return 0x14;   /* grass */
        case 'U': return 0x18;   /* light grass */
        case 'A': return 0x25;   /* asphalt */
        default:  return 0x00;
    }
}

void draw_rect(int x, int y, int w, int h, unsigned char color) {
    for (int row = y; row < y + h; row++)
        for (int col = x; col < x + w; col++)
            vga[row * SCREEN_W + col] = color;
}

void draw_tile(int col, int row, unsigned char color) {
    draw_rect(col * TILE, row * TILE, TILE, TILE, color);
}

/* draw a 16x16 sprite on grid square (col, row); flip = 1 mirrors it */
void draw_sprite(const char *sprite[16], int col, int row, int flip) {
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            char c = sprite[y][flip ? 15 - x : x];
            if (c == '.') continue;                 /* transparent */
            vga[(row * TILE + y) * SCREEN_W + col * TILE + x] = sprite_color(c);
        }
}