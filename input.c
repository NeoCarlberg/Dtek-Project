volatile int *gpio = (volatile int *) 0x040000E0;

void input_init(void) { *(gpio + 1) = 0; }   /* all pins are inputs */

int btn_down(void)  { return *gpio & 1; }
int btn_up(void)    { return *gpio & 2; }
int btn_right(void) { return *gpio & 4; }
int btn_left(void)  { return *gpio & 8; }