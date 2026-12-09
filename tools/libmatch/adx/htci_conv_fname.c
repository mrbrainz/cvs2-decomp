/* htci_2FB1D0/htci_conv_fname ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern size_t strlen(const char *);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int htci_is_inc_colon(const char *);
extern int htci_is_bgn_host(const char *);
extern const char D_003D9A90[];
extern char htg_ci_head_name[];
extern char htg_ci_root_dir[];

void htci_conv_fname(const char *src, char *dst) {
    int i;
    int len;
    char c;

    dst[0] = '\0';
    if (htci_is_inc_colon(src) == 0) {
        strcpy(dst, htg_ci_head_name);
    }
    if (htg_ci_root_dir[0] == '\0' && (src[0] == '\\' || src[0] == '/')) {
        src++;
    }
    if (htci_is_bgn_host(dst) == 1) {
        strcat(dst, htg_ci_root_dir);
        c = htg_ci_root_dir[strlen(htg_ci_root_dir) - 1];
        if (c != '\\' && c != '/' && c != '\0' && src[0] != '\\' && src[0] != '/') {
            strcat(dst, D_003D9A90);
        }
    }
    strcat(dst, src);
    len = strlen(dst);
    for (i = 0; i < len; i++) {
        if (dst[i] == '\\') {
            dst[i] = '/';
        }
    }
}
