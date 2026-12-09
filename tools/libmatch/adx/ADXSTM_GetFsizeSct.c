/* adxstm/ADXSTM_GetFsizeSct ee-gcc2.9-991111 -O2 -G0 */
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

Sint32 cvFsGetFileSize(const char *fname);

Sint32 ADXSTM_GetFsizeSct(const char *fname, Sint32 *nsct) {
    *nsct = (cvFsGetFileSize(fname) + 0x7FF) / 0x800;
    return 1;
}
