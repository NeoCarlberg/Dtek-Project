int main(void) {
    volatile int *gpio = (volatile int *) 0x040000E0;
    volatile int *leds = (volatile int *) 0x04000000;
    *(gpio + 1) = 0;
    while (1) *leds = *gpio;
}