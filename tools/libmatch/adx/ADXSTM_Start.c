typedef struct {
    signed char f_0;
    signed char stat;
    signed char f_2;
    signed char f_3;
    int f_4;
    int f_8;
    int f_c;
    int f_10;
    int f_14;
    char pad18[0x1C];
    int f_34;
} ADXSTM_OBJ;
int ADXSTM_Tell(ADXSTM_OBJ *stm);
int ADXSTM_Start(ADXSTM_OBJ *stm) {
    if (stm->f_14 == 0) {
        stm->f_34 = 0;
        stm->f_c = 0;
        stm->stat = 3;
    } else {
        stm->f_34 = 0;
        stm->stat = 2;
        stm->f_c = ADXSTM_Tell(stm);
        stm->f_3 = 0;
    }
    return 1;
}
