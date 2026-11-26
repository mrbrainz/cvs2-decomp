int memcmp(const void *, const void *, unsigned int);
extern char D_0037C8BC[];
extern char D_003F6468[];
extern char *_fswildcard;
int _fs_version(void) {
    char *ver = D_0037C8BC;
    return (memcmp(D_003F6468, ver, 4) != 0)
        && (memcmp(D_003F6468, _fswildcard, 4) != 0)
        && (memcmp(ver, _fswildcard, 4) != 0);
}
