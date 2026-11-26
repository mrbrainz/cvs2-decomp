/* dvci_2F9568/dvCiExecServer — ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;

typedef struct {
    s8 used;
    char pad[0x3F];
} DVCI_OBJ;

extern DVCI_OBJ dvg_ci_obj[40];
void dvCiExecHndl(DVCI_OBJ *ci);

void dvCiExecServer(void) {
    s32 i;

    for (i = 0; i < 40; i++) {
        if (dvg_ci_obj[i].used == 1) {
            dvCiExecHndl(&dvg_ci_obj[i]);
        }
    }
}
