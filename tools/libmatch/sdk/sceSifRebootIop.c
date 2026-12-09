/* scesifresetiop/sceSifRebootIop ee-gcc2.9-991111 -O2 -G0 */
extern char D_003C00C0[11];
extern char D_003C00D0[];
int printf(const char *, ...);
void sceSifInitRpc(unsigned int);
void sceSifExitRpc(void);
int sceSifResetIop(const char *, int);

int sceSifRebootIop(const char *img) {
    char buf[80];
    const char *cmd = D_003C00C0;
    const char *s;
    char *d;

    for (s = img; *s; s++) {
    }
    if (s + sizeof(D_003C00C0) - img > sizeof(buf)) {
        printf(D_003C00D0, img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while (*cmd) {
        *d++ = *cmd++;
    }
    while (*img) {
        *d++ = *img++;
    }
    *d = 0;
    return sceSifResetIop(buf, 0);
}
