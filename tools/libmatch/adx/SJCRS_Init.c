/* sjcrs/SJCRS_Init — ee-gcc2.9-991111 -O2 */
typedef int s32;

volatile s32 sjcrs_lvl;

void SJCRS_Init(void) {
    sjcrs_lvl = 0;
}
