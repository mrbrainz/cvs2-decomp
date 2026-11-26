void PS2RNA_SetPlaySw(void *rna, int sw);
void PS2RNA_SetTransSw(void *rna, int sw);
void PS2RNA_Destroy(void *rna);

void ADXRNA_Destroy(void *rna) {
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
}
