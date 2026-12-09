/* lf/sceSifLoadModuleBuffer ee-gcc2.9-991111 -O2 -G0 */
int _sceSifLoadModuleBuffer(void *, int, const char *, int *);
int sceSifLoadModuleBuffer(void *addr, int size, const char *args) {
    int result;
    return _sceSifLoadModuleBuffer(addr, size, args, &result);
}
