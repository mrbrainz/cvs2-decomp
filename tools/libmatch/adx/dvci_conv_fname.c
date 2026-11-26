extern char dvg_ci_root_dir[];
extern char D_003D96C8[];
extern char D_003D96D0[];

char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strlen(const char *);
int strcmp(const char *, const char *);
void dvci_to_large_to_yen(char *);

void dvci_conv_fname(char *src, char *dst) {
    strcpy(dst, dvg_ci_root_dir);
    if (src[0] != 0x2F && src[0] != 0x5C) {
        strcat(dst, D_003D96C8);
    }
    strcat(dst, src);
    if (strcmp(&dst[strlen(dst) - 2], D_003D96D0) != 0) {
        strcat(dst, D_003D96D0);
    }
    dvci_to_large_to_yen(dst);
}
