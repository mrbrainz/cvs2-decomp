typedef signed char Sint8;

typedef struct {
    Sint8 used;
    Sint8 stat;
} ADXSTM_OBJ;
typedef ADXSTM_OBJ *ADXSTM;

void adxstmf_stat_exec(ADXSTM stm);

void ADXSTMF_ExecHndl(ADXSTM stm) {
    if (stm->stat == 2) {
        adxstmf_stat_exec(stm);
    }
}
