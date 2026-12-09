/* scemcinit/mceStorePwd ee-gcc2.9-991111 -O2 -G0 */
extern char D_003F75C0[1024];
#define UNCACHED(p) ((char *)((unsigned int)(p) | 0x20000000))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);

void mceStorePwd(char *pwd) {
    int len;

    if (pwd != 0) {
        len = MIN(strlen(UNCACHED(D_003F75C0)), 1023);
        memcpy(pwd, UNCACHED(D_003F75C0), len);
        pwd[len] = 0;
    }
}
