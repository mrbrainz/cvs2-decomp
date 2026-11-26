/* adxt_2F5220/adxt_stat_decend — ee-gcc2.9-991111 -O2 */
typedef struct {
    signed char f_0;
    signed char stat;
    char pad2[0xA];
    void *rna;
} ADXT_OBJ;

int ADXRNA_GetNumData(void *);
void ADXRNA_SetPlaySw(void *, int);
int adxt_dbg_rna_ndata;

void adxt_stat_decend(ADXT_OBJ *adxt) {
    adxt_dbg_rna_ndata = ADXRNA_GetNumData(adxt->rna);
    if (ADXRNA_GetNumData(adxt->rna) <= 0x200) {
        ADXRNA_SetPlaySw(adxt->rna, 0);
        adxt->stat = 5;
    }
}
