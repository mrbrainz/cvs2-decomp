/* adxt_2F0540/ADXT_ResetLibrary — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXT_Init();                                /* extern */
s32 adxt_init_cnt;

void ADXT_ResetLibrary(void) {
    adxt_init_cnt = 0;
    ADXT_Init();
}
