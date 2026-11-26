/* adxstm/ADXSTM_SetSj */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXSTM_SetSj(void *arg0, void **arg1) {
    s32 temp_v0;

    M2C_FIELD(arg0, void ***, 4) = arg1;
    temp_v0 = M2C_FIELD(*arg1, s32 (**)(void **, M2C_UNK), 0x24)(arg1, 0);
    M2C_FIELD(arg0, s32 *, 0x18) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_v0;
}
