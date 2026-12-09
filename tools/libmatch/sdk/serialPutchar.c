/* kputchar/serialPutchar ee-gcc2.9-991111 -O2 -G0 */
int kputchar(int);
void serialPutchar(int c) {
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(c);
    }
}
