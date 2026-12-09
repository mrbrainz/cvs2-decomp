/* srd/SRD_ReqRdHst ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
int SRD_ReqRdHst(int fd, void *buf, int size) {
    int ret;
    if (srd_obj.stat == 0 || srd_obj.stat == 3 || srd_obj.stat == 9) {
        srd_reset_obj();
        srd_obj.dev = 2;
        srd_obj.stat = 1;
        srd_obj.fd = fd;
        srd_obj.hbuf = buf;
        srd_obj.hsize = size;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
