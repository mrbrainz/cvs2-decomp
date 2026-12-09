/* htci_2FB1D0/htCiSetAccessName ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
extern char *strcpy(char *, const char *);
extern const char D_003D9BE0[];
extern char htg_ci_head_name[];

void htCiSetAccessName(const char *name) {
    if (name != 0) {
        strcpy(htg_ci_head_name, name);
    } else {
        memcpy(htg_ci_head_name, D_003D9BE0, 6);
    }
}
