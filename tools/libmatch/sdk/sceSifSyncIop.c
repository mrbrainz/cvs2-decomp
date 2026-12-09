/* scesifresetiop/sceSifSyncIop ee-gcc2.9-991111 -O2 -G0 */
int sceSifGetReg(unsigned int);
void sceResetttyinit(void);

int sceSifSyncIop(void) {
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        return 1;
    }
    return 0;
}
