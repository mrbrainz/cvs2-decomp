typedef struct {
    int f0;
    void *sjiop;
    void *sjtmp;
} PS2RNA_SUB;

typedef struct {
    int pad[2];
    PS2RNA_SUB *sub[2];
} PS2RNA_OBJ;

void *PS2RNA_GetSjiop(PS2RNA_OBJ *rna, int ch) {
    return rna->sub[ch]->sjiop;
}
