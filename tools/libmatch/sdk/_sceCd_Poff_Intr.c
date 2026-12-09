/* scecd/_sceCd_Poff_Intr ee-gcc2.9-991111 -O2 -G0 */
extern void (*D_003F6984)(int);
extern int D_003F6988;
extern int Init_seq;

void _sceCd_Poff_Intr(void) {
    if (D_003F6984 != 0 && Init_seq == 0) {
        D_003F6984(D_003F6988);
    }
}
