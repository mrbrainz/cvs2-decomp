/* htci_2FB1D0/htci_is_bgn_host ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
extern int strcmp(const char *, const char *);
extern const char D_003D9A88[];

int htci_is_bgn_host(const char *fname) {
    char buf[6];

    memcpy(buf, fname, 4);
    buf[5] = '\0';
    return strcmp(buf, D_003D9A88) == 0;
}
