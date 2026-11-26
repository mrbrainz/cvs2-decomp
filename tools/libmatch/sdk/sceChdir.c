/* scefs/sceChdir — ee-gcc2.9-991111 -O2 -G0 */
int _sceCallCode(int, int);
int sceChdir(int a0) {
    return _sceCallCode(a0, 0x12);
}
