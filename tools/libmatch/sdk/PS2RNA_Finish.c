/* ps2rna/PS2RNA_Finish — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DTX_Finish();                               /* extern */
M2C_UNK SJRMT_Finish();                             /* extern */
M2C_UNK SJX_Finish();                               /* extern */
s32 ps2rna_init_cnt;

void PS2RNA_Finish(void) {
    s32 temp_v0;

    temp_v0 = ps2rna_init_cnt - 1;
    ps2rna_init_cnt = temp_v0;
    if (temp_v0 == 0) {
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}
