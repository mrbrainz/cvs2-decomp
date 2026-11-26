/* dvci_2F9568/dvCiStopTr */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK InvalidDCache(s32, s32);                    /* extern */
M2C_UNK SRD_Break();                                /* extern */
M2C_UNK dvCiExecHndl(void *);                       /* extern */
M2C_UNK dvci_call_errfn(M2C_UNK, M2C_UNK *);        /* extern */
extern char D_003D9668[];

void dvCiStopTr(void *arg0) {
    s32 temp_a0;

    if (arg0 == NULL) {
        dvci_call_errfn(0, D_003D9668);
        return;
    }
    if (M2C_FIELD(arg0, s8 *, 2) != 0) {
        dvCiExecHndl(arg0);
        if (M2C_FIELD(arg0, s8 *, 2) == 2) {
            SRD_Break();
        }
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x14);
        InvalidDCache(temp_a0, (temp_a0 + (M2C_FIELD(arg0, s32 *, 0x10) << 0xB)) - 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
}
