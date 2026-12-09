/* srd/SRD_ExecServer ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct { int dev; int stat; int lsn; int nsct; void *buf; sceCdRMode mode; int fd; void *hbuf; int hsize; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
extern volatile int SRD_enter_fg;
void srd_check_err_dvd(void);
void srd_exec_dvd(void);
void srd_exec_hst(void);
void SRD_ExecServer(void) {
    if (SRD_enter_fg == 1) {
        return;
    }
    SRD_enter_fg = 1;
    if (srd_obj.dev == 1) {
        srd_check_err_dvd();
        if (srd_obj.stat == 9) {
            SRD_enter_fg = 0;
            return;
        }
        srd_exec_dvd();
    }
    if (srd_obj.dev == 2) {
        srd_exec_hst();
    }
    SRD_enter_fg = 0;
}
