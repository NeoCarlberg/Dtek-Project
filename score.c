/* score.c - shows the score on the 7-segment displays
 * show_score written by Neo Carlberg
 * table[] and set_displays() are from lab 3
 */

/* lab 3: segment patterns for 0-9 */
static const int table[10] = {
    0b01000000, // 0
    0b01111001, // 1
    0b00100100, // 2
    0b00110000, // 3
    0b00011001, // 4
    0b00010010, // 5
    0b00000010, // 6
    0b01111000, // 7
    0b00000000, // 8
    0b00011000, // 9
};

/* lab 3: write one digit to display 1-6 */
void set_displays(int display_number, int value) {
    volatile unsigned int *dis_ptr =
        (unsigned int *)(0x04000050 + 0x10 * (display_number - 1));
    *dis_ptr = table[value];
}

/* show score on all six displays */
void show_score(int score) {
    for (int i = 1; i <= 6; i++) {
        set_displays(i, score % 10); 
        score = score / 10;           
    }
}