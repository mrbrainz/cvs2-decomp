/* rnacrs/RNACRS_Unlock — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 rna_crs_lvl;

void RNACRS_Unlock(void) {
    rna_crs_lvl -= 1;
}
