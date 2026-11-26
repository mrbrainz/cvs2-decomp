/* ps2rna/PS2RNA_SetBitPerSmpl */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK printf(M2C_UNK *);                          /* extern */
extern char D_003DA050[];

void PS2RNA_SetBitPerSmpl(s32 unused_arg0, s32 arg1) {
    if (arg1 != 0x10) {
        printf(D_003DA050);
    for (;;);
    }
}
