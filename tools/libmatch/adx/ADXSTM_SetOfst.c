typedef int s32;

typedef struct {
    s32 unk0;
    s32 unk4;
    void *fid;
    s32 unkC;
    s32 ofst;
} ADXSTM_OBJ;

s32 ADXSTM_Seek(ADXSTM_OBJ *stm, s32 pos);

void ADXSTM_SetOfst(ADXSTM_OBJ *stm, s32 ofst) {
    stm->ofst = ofst;
    ADXSTM_Seek(stm, 0);
}
