/* sjcrs/SJCRS_Unlock — ee-gcc2.9-991111 -O2 */
typedef int s32;

volatile s32 sjcrs_lvl;

void SJCRS_Unlock(void) {
    sjcrs_lvl--;
    if (sjcrs_lvl == 0) {
    }
}
