/* ps2rna/ps2rna_rcvcbf ee-gcc2.9-991111 -O2 -G0 */
typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;
typedef unsigned int Uint32;

typedef struct {
    Sint8 *data;
    Sint32 len;
} SJCK;

typedef struct SJ_OBJ *SJ;
typedef struct {
    void *f_0[5];
    void (*Reset)(SJ sj);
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
    void *sjrmt;
    SJ sjuni;
    void *sjx;
    SJCK ck;
} PSJ_OBJ;
typedef PSJ_OBJ *PSJ;

typedef struct {
    Sint8 used;
    Sint8 f_1;
    Sint8 stat;
    Sint8 f_3;
    Sint32 f_4[10];
    Sint32 dmaid;
} DTR_OBJ;
typedef DTR_OBJ *DTR;

typedef struct {
    Sint8 used;
    Sint32 maxch;
    PSJ psj[2];
    DTR dtr[2];
    SJ sj[2];
    Sint32 iophn;
    Sint8 playsw;
    Sint8 playsw_old;
    Sint8 nch;
    Sint8 nch_old;
    Sint32 sfreq;
    Sint32 sfreq_old;
    Sint32 vol;
    Sint32 vol_old;
    Sint32 pan[2];
    Sint32 f_40[2];
    Sint8 transsw;
    Sint8 f_49;
    Sint32 f_4c[2];
} PS2RNA_OBJ;
typedef PS2RNA_OBJ *PS2RNA;

void ps2rna_rcvcbf(void *obj, Sint32 *buf) {
    Sint32 i;
    Sint32 n;

    if (buf == 0) {
        for (;;) {
        }
    }
    n = buf[0];
    for (i = 0; i < n; i++) {
    }
}
