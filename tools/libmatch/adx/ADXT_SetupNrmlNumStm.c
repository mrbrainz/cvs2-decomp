/* adxstm/ADXT_SetupNrmlNumStm — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxstmf_nrml_num;
extern s32 adxstmf_nrml_ofst;

void ADXT_SetupNrmlNumStm(s32 arg0) {
    adxstmf_nrml_num = arg0;
    adxstmf_nrml_ofst = 0x28 - arg0;
}
