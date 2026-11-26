/* sjrmt/SJRMT_Finish */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DTX_Finish();                               /* extern */
extern s32 sjrmt_init_cnt;

void SJRMT_Finish(void) {
    s32 temp_v0;

    temp_v0 = sjrmt_init_cnt - 1;
    sjrmt_init_cnt = temp_v0;
    if (temp_v0 == 0) {
        DTX_Finish();
    }
}
