typedef struct { char p[0xC]; void *rna; char q[0x30]; short outvol; } ADXT_OBJ;
void ADXRNA_SetOutVol(void *rna, int vol);
void ADXT_SetOutVol(ADXT_OBJ *adxt, int vol) { adxt->outvol = vol; ADXRNA_SetOutVol(adxt->rna, vol); }
