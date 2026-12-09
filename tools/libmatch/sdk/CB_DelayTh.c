/* scecd/CB_DelayTh ee-gcc2.9-991111 -O2 -G0 */
int iSignalSema(int);

void CB_DelayTh(int id, unsigned short time, int sema) {
    iSignalSema(sema);
    __asm__("sync.l; ei");
}
