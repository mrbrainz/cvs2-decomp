/* lf/sceSifLoadElf — ee-gcc2.9-991111 -O2 -G0 */
extern char D_003C00B8[];
int _sceSifLoadElfPart(const char *, const char *, void *, int);
int sceSifLoadElf(const char *name, void *data) {
    return _sceSifLoadElfPart(name, D_003C00B8, data, 1);
}
