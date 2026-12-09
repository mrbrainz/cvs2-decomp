/* lf/sceSifLoadModule ee-gcc2.9-991111 -O2 -G0 */
int _sceSifLoadModule(const char *, int, const char *, int *, int);
int sceSifLoadModule(const char *name, int size, const char *args) {
    int result;
    return _sceSifLoadModule(name, size, args, &result, 0);
}
