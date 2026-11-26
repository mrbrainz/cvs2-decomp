/* ps2rna/PS2RNA_ClearBuf */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK printf(M2C_UNK *);                          /* extern */
extern char D_003D9FD8[];

void PS2RNA_ClearBuf(void) {
    printf(D_003D9FD8);
    for (;;);
}
