typedef int s32;
typedef struct {
    s32 unk0;
    s32 unk4;
    void *fid;
    s32 unkC;
    s32 ofst;
} ADXSTM_OBJ;
s32 cvFsTell(void *fid);
s32 ADXSTM_Tell(ADXSTM_OBJ *stm) {
    if (stm->fid != 0) {
        return cvFsTell(stm->fid) - stm->ofst;
    }
    return 0;
}
