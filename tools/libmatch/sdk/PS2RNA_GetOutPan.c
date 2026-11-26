typedef struct {
    int pad[14];
    int outpan[2];
} PS2RNA_OBJ;

int PS2RNA_GetOutPan(PS2RNA_OBJ *rna, int ch) {
    return rna->outpan[ch];
}
