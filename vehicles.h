/* Written by Adam Wahren */
#ifndef VEHICLES_H
#define VEHICLES_H

void vehicles_init(void);     
void vehicles_scroll(void);   
void vehicles_draw(void);     
void vehicles_update(void);   
int  vehicles_hit(int col, int row);  

#endif