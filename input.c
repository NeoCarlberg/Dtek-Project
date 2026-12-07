/* Written by Adam Wahren and Neo Carlberg */
volatile int *gpio = (volatile int *)0x040000E0;

#define BTN1 (1 << 7)
#define BTN2 (1 << 5)
#define BTN3 (1 << 3)
#define BTN4 (1 << 1)

void input_init(void) { *(gpio + 1) = 0; }

int btn_up(void) { return *gpio & BTN1; }
int btn_down(void) { return *gpio & BTN2; }
int btn_right(void) { return *gpio & BTN3; }
int btn_left(void) { return *gpio & BTN4; }

/* KEY1 */
volatile int *key = (volatile int *)0x040000D0;

int btn_restart(void) { return *key & 1; }