/* sjcrs/SJCRS_Lock — ee-gcc2.9-991111 -O2 */
typedef int s32;

volatile s32 sjcrs_lvl;

void SJCRS_Lock(void) {
    if (sjcrs_lvl == 0) {
    }
    sjcrs_lvl++;
}
