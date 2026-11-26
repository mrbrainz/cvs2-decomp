int memcmp(const void *, const void *, unsigned int);
extern char D_0037C8BC[];
extern char D_003F68E8[];
extern char *_lfwildcard;
int _lf_version(void) {
    char *ver = D_0037C8BC;
    return (memcmp(D_003F68E8, ver, 4) != 0)
        && (memcmp(D_003F68E8, _lfwildcard, 4) != 0)
        && (memcmp(ver, _lfwildcard, 4) != 0);
}
