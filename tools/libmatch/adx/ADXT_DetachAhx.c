/* adxt_2F36B0/ADXT_DetachAhx — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK (*ahxdetachfunc)();

void ADXT_DetachAhx(void) {
    if (ahxdetachfunc != NULL) {
(*ahxdetachfunc)();
    }
}
