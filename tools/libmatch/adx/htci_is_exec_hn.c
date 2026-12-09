/* htci_2FA770/htci_is_exec_hn ee-gcc2.9-991111 -O2 -G0 */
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

int htci_is_exec_hn(void)
{
    HTCI p = htg_ci_obj;

    do {
        if (p->used == 1) {
            if (p->stat == 2)
                return 1;
        }
        p++;
    } while ((int)p < (int)&htg_ci_obj[13]);
    return 0;
}
