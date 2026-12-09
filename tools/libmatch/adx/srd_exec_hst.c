/* srd/srd_exec_hst ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
int sceRead(int, void *, int);
int sceIoctl(int, int, void *);
void srd_exec_hst(void) {
    int arg;
    int n;
    if (srd_obj.stat == 1) {
        n = sceRead(srd_obj.fd, srd_obj.hbuf, srd_obj.hsize);
        if (n < 0) {
            srd_obj.err = n;
            srd_obj.stat = 9;
        } else {
            srd_obj.stat = 2;
        }
    }
    if (srd_obj.stat == 2) {
        if (sceIoctl(srd_obj.fd, 1, &arg) < 0) {
            srd_obj.stat = 9;
            srd_obj.err = -1;
        } else if (arg == 0) {
            srd_obj.stat = 3;
        }
    }
}
