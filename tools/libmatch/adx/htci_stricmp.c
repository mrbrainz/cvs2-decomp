/* htci_2FB1D0/htci_stricmp ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern size_t strlen(const char *);
extern int htci_charicmp(signed char a, signed char b);

int htci_stricmp(const char *a, const char *b) {
    int len;
    int i;

    len = strlen(a);
    if (len != (int)strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (htci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}
