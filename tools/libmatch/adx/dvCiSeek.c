/* dvci_2F9568/dvCiSeek ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char pad3;
    int fsize;
    int fsct;
    int ofst;
    int rdsct;
    void *buf;
    sceCdlFILE fp;
    sceCdRMode rmode;
} DVCI_OBJ;
typedef DVCI_OBJ *DVCI;
void dvci_call_errfn(void *, const char *);
extern const char D_003D9668[];

int dvCiSeek(DVCI ci, int ofst, int mode)
{
    if (ci == 0) {
        dvci_call_errfn(0, D_003D9668);
        return 0;
    }
    if (mode == 0) {
        ci->ofst = ofst;
    } else if (mode == 2) {
        ci->ofst = ci->fsct + ofst;
    } else if (mode == 1) {
        ci->ofst += ofst;
    }
    ci->ofst = (ci->ofst < ci->fsct) ? ci->ofst : ci->fsct;
    ci->ofst = (ci->ofst > -1) ? ci->ofst : 0;
    return ci->ofst;
}
