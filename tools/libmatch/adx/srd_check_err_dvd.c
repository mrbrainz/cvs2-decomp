/* srd/srd_check_err_dvd ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
extern char D_003D9258[];
int sceCdGetError(void);
void srd_check_err_dvd(void) {
    int err;
    if (srd_obj.stat != 2) {
        return;
    }
    err = sceCdGetError();
    if (!(err >= 0x30 && err <= 0x32) && err != 0x14 && err != 0x10 && err != 0x11 && err != 0x12) {
        return;
    }
    srd_obj.stat = 9;
    srd_obj.err = err;
    printf(D_003D9258, err);
}
