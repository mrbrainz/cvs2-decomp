/* htci_2FB1D0/htCiSetRootDir ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern const char D_003D9A90[];
extern char htg_ci_root_dir[];

void htCiSetRootDir(const char *dir) {
    if (dir == 0) {
        htg_ci_root_dir[0] = '\0';
        return;
    }
    if (dir[0] != '/' && dir[0] != '\\') {
        memcpy(htg_ci_root_dir, D_003D9A90, 2);
    } else {
        htg_ci_root_dir[0] = '\0';
    }
    strcpy(htg_ci_root_dir, dir);
}
