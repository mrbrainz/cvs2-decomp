/* ps2rna/ps2rna_finish_psj — ee-gcc2.9-991111 -O2 */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK SJRMT_Destroy(s32);                         /* extern */
M2C_UNK SJX_Destroy(s32);                           /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK sceSifFreeIopHeap(s32);                     /* extern */
extern s8 ps2psj_alloc_flag __attribute__((section(".sdata")));
extern s32 ps2psj_iop_work0 __attribute__((section(".sdata")));
typedef struct { char b[0x18]; } REC_ps2psj_obj;
extern REC_ps2psj_obj ps2psj_obj[];
extern s32 ps2rna_max_voice __attribute__((section(".sdata")));

void ps2rna_finish_psj(void) {
    s32 temp_a0;
    s32 temp_a0_3;
    s32 var_s1;
    void **temp_a0_2;
    void *temp_s0;

    var_s1 = 0;
    if (ps2rna_max_voice > 0) {
        do {
            temp_s0 = &ps2psj_obj[var_s1];
            temp_a0 = M2C_FIELD(temp_s0, s32 *, 4);
            if (temp_a0 != 0) {
                SJRMT_Destroy(temp_a0);
            }
            temp_a0_2 = M2C_FIELD(temp_s0, void ***, 8);
            if (temp_a0_2 != NULL) {
                M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **), 0xC)(temp_a0_2);
            }
            temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 0xC);
            if (temp_a0_3 != 0) {
                SJX_Destroy(temp_a0_3);
            }
            var_s1 += 1;
            memset(temp_s0, 0, 0x18);
        } while (var_s1 < ps2rna_max_voice);
    }
    if (ps2psj_alloc_flag == 1) {
        sceSifFreeIopHeap(ps2psj_iop_work0);
        ps2psj_iop_work0 = 0;
        ps2psj_alloc_flag = 0;
    }
}
