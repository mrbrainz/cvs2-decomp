/* ps2rna/PS2RNA_ClearOverflow */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK printf(M2C_UNK *);                          /* extern */
extern char D_003DA0D0[];

void PS2RNA_ClearOverflow(void) {
    printf(D_003DA0D0);
    for (;;);
}
