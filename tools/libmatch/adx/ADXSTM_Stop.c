typedef struct {
    signed char f_0;
    signed char stat;
    signed char f_2;
    signed char f_3;
    int f_4;
    void *f_8;
} ADXSTM_OBJ;
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void cvFsStopTr(void *);
void ADXSTM_Stop(ADXSTM_OBJ *stm) {
    ADXCRS_Lock();
    if (stm->f_2 == 1 && stm->f_8 != 0) {
        cvFsStopTr(stm->f_8);
        stm->f_2 = 0;
    }
    ADXCRS_Unlock();
    stm->stat = 1;
}
