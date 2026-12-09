/* htci_2FA770/htCiExecHndl ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char phase;
    int unk4;
    int unk8;
    int fd;
    int fsize;
    int fsct;
    int pos;
    void *buf;
    int nsct;
} HTCI_OBJ;
typedef HTCI_OBJ *HTCI;
typedef struct {
    int fd;
    int size;
} FSTATE;
extern HTCI_OBJ htg_ci_obj[13];
int htci_is_all_excute(void);
int sceLseek(int, int, int);
int SRD_ReqRdHst(int, void *, int);
int printf(const char *, ...);
extern const char D_003D9818[];

void htCiExecHndl(HTCI ci)
{
    unsigned char phase;
    int st;

    if (ci->stat == 2 && htci_is_all_excute() != 0 && ci->unk8 == 0) {
        st = ci->phase;
        phase = ci->phase;
        if (st == 0) {
            ci->phase = 1;
            phase = 1;
        } else if (st == 1) {
            ci->phase = 2;
            phase = 2;
        } else if (st == 2) {
            ci->pos = ci->pos + ci->nsct;
            ci->stat = 1;
            ci->phase = 0;
            phase = 0;
        }
        if ((signed char)phase == 1) {
            sceLseek(ci->fd, ci->pos << 11, 0);
        } else if ((signed char)phase == 2) {
            if (SRD_ReqRdHst(ci->fd, ci->buf, ci->nsct << 11) == 0)
                printf(D_003D9818);
        }
    }
}
