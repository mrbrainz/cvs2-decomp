/* scefs/sceRmdir — ee-gcc2.9-991111 -O2 -G0 */
int _sceCallCode(int, int);
int sceRmdir(int a0) {
    return _sceCallCode(a0, 0x8);
}
