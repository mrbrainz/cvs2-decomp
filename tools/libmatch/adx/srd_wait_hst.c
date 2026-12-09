/* srd/srd_wait_hst ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
int sceIoctl(int, int, void *);
void srd_wait(void);
void srd_wait_hst(void) {
    int arg;
    int i;
    int ret;
    arg = 1;
    i = 0;
    while (arg == 1) {
        ret = sceIoctl(srd_obj.fd, 1, &arg);
        if (ret < 0) {
            srd_obj.stat = 9;
            srd_obj.err = ret;
            break;
        }
        srd_wait();
        i++;
        if (i > 0xFFFFFF) {
            break;
        }
    }
}
