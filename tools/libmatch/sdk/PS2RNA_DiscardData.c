/* ps2rna/PS2RNA_DiscardData */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK printf(M2C_UNK *);                          /* extern */
extern char D_003DA118[];

void PS2RNA_DiscardData(void) {
    printf(D_003DA118);
    for (;;);
}
