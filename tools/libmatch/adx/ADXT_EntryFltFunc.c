/* adxt_2F36B0/ADXT_EntryFltFunc */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXSJD_EntryFltFunc(s32);                   /* extern */

void ADXT_EntryFltFunc(void *arg0) {
    ADXSJD_EntryFltFunc(M2C_FIELD(arg0, s32 *, 4));
}
