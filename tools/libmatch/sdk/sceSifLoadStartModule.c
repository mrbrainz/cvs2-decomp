/* lf/sceSifLoadStartModule — ee-gcc2.9-991111 -O2 -G0 */
int _sceSifLoadModule(int, int, int, int, int);
int sceSifLoadStartModule(int a0, int a1, int a2, int a3) {
    return _sceSifLoadModule(a0, a1, a2, a3, 0);
}
