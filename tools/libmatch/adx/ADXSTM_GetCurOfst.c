typedef int Sint32;
typedef int Bool;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 start_ofst;
} ADXSTM_OBJ;
typedef ADXSTM_OBJ *ADXSTM;

Sint32 ADXSTM_Tell(ADXSTM stm);

Bool ADXSTM_GetCurOfst(ADXSTM stm, Sint32 *ofst) {
    *ofst = ADXSTM_Tell(stm) - stm->start_ofst;
    return 1;
}
