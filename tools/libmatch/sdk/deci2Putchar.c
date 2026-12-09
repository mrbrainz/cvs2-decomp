/* kputchar/deci2Putchar ee-gcc2.9-991111 -O2 -G0 */
extern int count;
extern char D_003F3600[128];
int kputs(char *);
void deci2Putchar(int c) {
    if (count >= 126) {
        count = 0;
        D_003F3600[127] = 0;
        kputs(D_003F3600);
    }
    if (c == '\n') {
        D_003F3600[count] = c;
        D_003F3600[count + 1] = 0;
        count = 0;
        kputs(D_003F3600);
    } else {
        D_003F3600[count++] = c;
    }
}
