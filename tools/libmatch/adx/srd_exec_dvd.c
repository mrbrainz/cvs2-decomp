/* srd/srd_exec_dvd ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
int sceCdRead(int, int, void *, sceCdRMode *);
int sceCdSync(int);
void srd_exec_dvd(void) {
    if (srd_obj.stat == 1) {
        if (sceCdRead(srd_obj.lsn, srd_obj.nsct, srd_obj.buf, &srd_obj.mode) == 1) {
            srd_obj.stat = 2;
        } else {
            srd_obj.stat = 9;
            srd_obj.err = -1;
        }
    }
    if (srd_obj.stat == 2) {
        if (sceCdSync(1) == 0) {
            srd_obj.stat = 3;
        }
    }
}
