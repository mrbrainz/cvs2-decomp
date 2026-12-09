/* adxstm/adxstmf_stat_exec ee-gcc2.9-991111 -O2 */
typedef signed char Sint8;
typedef int Sint32;

typedef struct {
    Sint8 *data;
    Sint32 len;
} SJCK;

typedef struct SJ_OBJ *SJ;
typedef struct {
    void *f_0[6];
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
} SJ_IF;
struct SJ_OBJ {
    SJ_IF *vtbl;
};

typedef struct {
    Sint8 used;
    Sint8 stat;
    Sint8 rdflg;
    Sint8 rtrycnt;
    SJ sj;
    void *cvfs;
    Sint32 f_c;
    Sint32 ofst;
    Sint32 fsize;
    Sint32 f_18;
    Sint32 f_1c;
    Sint32 nrdsct;
    SJCK ck;
    Sint32 rdsct;
    Sint32 eos;
    Sint32 f_34;
    void (*eosfunc)(void *obj);
    void *eosobj;
} ADXSTM_OBJ;
typedef ADXSTM_OBJ *ADXSTM;

Sint32 cvFsGetStat(void *cvfs);
Sint32 cvFsReqRd(void *cvfs, Sint32 nsct, void *buf);
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
Sint32 ADXSTM_Tell(ADXSTM stm);
void adxstm_sj_internal_error(void);
Sint32 adxstmf_num_rtry;

void adxstmf_stat_exec(ADXSTM stm) {
    SJ sj;
    SJCK ck1;
    SJCK ck2;
    Sint32 stat;
    Sint32 nbyte;
    Sint32 nsct;
    Sint32 rest;
    SJCK *ck;

    sj = stm->sj;
    if (stm->rdflg == 1) {
        stat = cvFsGetStat(stm->cvfs);
        if (stat == 1) {
            nbyte = stm->nrdsct * 0x800;
            SJ_SplitChunk(&stm->ck, nbyte, &ck1, &ck2);
            sj->vtbl->PutChunk(sj, 1, &ck1);
            sj->vtbl->UngetChunk(sj, 0, &ck2);
            if (ADXSTM_Tell(stm) == stm->eos && stm->eosfunc != 0) {
                stm->eosfunc(stm->eosobj);
            }
            stm->f_34 += nbyte;
            stm->rdflg = 0;
            if (ADXSTM_Tell(stm) >= (stm->fsize + 0x7FF) / 0x800) {
                stm->stat = 3;
            }
            stm->rtrycnt = 0;
        } else if (stat == 3) {
            sj->vtbl->UngetChunk(sj, 0, &stm->ck);
            if (adxstmf_num_rtry >= 0) {
                if (stm->rtrycnt >= adxstmf_num_rtry) {
                    stm->stat = 4;
                } else {
                    stm->rtrycnt++;
                }
            }
            stm->rdflg = 0;
        }
    }
    if (stm->rdflg == 0) {
        if (sj == 0 || sj->vtbl == 0) {
            adxstm_sj_internal_error();
            return;
        }
        if (sj->vtbl->GetNumData(sj, 1) < stm->f_1c) {
            ck = &stm->ck;
            sj->vtbl->GetChunk(sj, 0, stm->f_18, ck);
            nsct = stm->ck.len / 0x800;
            rest = stm->eos;
            rest -= ADXSTM_Tell(stm);
            nsct = (nsct < rest) ? nsct : rest;
            nsct = (nsct < stm->rdsct) ? nsct : stm->rdsct;
            if (nsct == 0) {
                sj->vtbl->UngetChunk(sj, 0, ck);
                return;
            }
            stm->nrdsct = cvFsReqRd(stm->cvfs, nsct, stm->ck.data);
            if (stm->nrdsct <= 0) {
                sj->vtbl->UngetChunk(sj, 0, ck);
                if (cvFsGetStat(stm->cvfs) == 3) {
                    if (adxstmf_num_rtry >= 0) {
                        if (stm->rtrycnt >= adxstmf_num_rtry) {
                            stm->stat = 4;
                        } else {
                            stm->rtrycnt++;
                        }
                    }
                }
            } else {
                stm->rdflg = 1;
            }
        }
    }
}
