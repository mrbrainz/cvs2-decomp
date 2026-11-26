/* dvci_2F9568/dvCiClose */
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK dvCiStopTr();                               /* extern */
M2C_UNK dvci_free(void *);                          /* extern */

void dvCiClose(void *arg0) {
    if (arg0 != NULL) {
        if ((u8) M2C_FIELD(arg0, u8 *, 2) >= 2U) {
            dvCiStopTr();
        }
        M2C_FIELD(arg0, s8 *, 0) = 0;
        dvci_free(arg0);
    }
}
