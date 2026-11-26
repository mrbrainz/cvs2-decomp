/* htci_2FA770/htCiClose */
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK htCiStopTr();                               /* extern */
M2C_UNK htci_free(void *);                          /* extern */
M2C_UNK htci_wait_io();                             /* extern */
M2C_UNK printf(M2C_UNK *);                          /* extern */
s32 sceClose(s32);                                  /* extern */
extern char D_003D9A10[];

void htCiClose(void *arg0) {
    if (arg0 != NULL) {
        if ((u8) M2C_FIELD(arg0, u8 *, 2) >= 2U) {
            htCiStopTr();
        }
        if (M2C_FIELD(arg0, s8 *, 1) == 0) {
            htci_wait_io();
            if (sceClose(M2C_FIELD(arg0, s32 *, 0xC)) < 0) {
                printf(D_003D9A10);
            }
        }
        M2C_FIELD(arg0, s8 *, 0) = 0;
        htci_free(arg0);
    }
}
