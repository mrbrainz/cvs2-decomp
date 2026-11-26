/* lsc_2FBDE0/LSC_CallStatFunc — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK (*lsc_stat_func)(s32, s32);
s32 lsc_stat_obj1;
s32 lsc_stat_obj2;

void LSC_CallStatFunc(void) {
    if (lsc_stat_func != NULL) {
(*lsc_stat_func)(lsc_stat_obj1, lsc_stat_obj2);
    }
}
