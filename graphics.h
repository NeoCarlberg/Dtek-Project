#ifndef GRAPHICS_H
#define GRAPHICS_H

#define SCREEN_W 320
#define SCREEN_H 240
#define TILE     16          /* the grid is 20 x 15 squares */
#define COLS     (SCREEN_W / TILE)
#define ROWS     (SCREEN_H / TILE)
#define BLACK    0x00

void draw_rect(int x, int y, int w, int h, unsigned char color);
void draw_tile(int col, int row, unsigned char color);
void draw_sprite(const char *sprite[16], int col, int row, int flip);
void draw_text(const char *s, int x, int y, int scale, unsigned char color);
int  draw_label(const char *s, int y, int scale, unsigned char color);

#endif