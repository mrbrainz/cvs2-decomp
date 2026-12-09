/* ps2rna/PS2RNA_Create ee-gcc2.9-991111 -O2 -G0 */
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
    Sint32 f_4c;
    Sint32 f_50;
} PS2RNA_OBJ;
typedef PS2RNA_OBJ *PS2RNA;

extern PS2RNA_OBJ ps2rna_obj[8];
int printf(const char *fmt, ...);
void *memset(void *s, int c, Uint32 n);
DTR DTR_Create(SJ sj, SJ sjuni);
void DTR_Destroy(DTR dtr);
Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *prm, Sint32 nprm, Sint32 *ret, Sint32 nret);
PSJ ps2rna_get_psj(void);
void ps2rna_release_psj(PSJ psj);

PS2RNA PS2RNA_Create(SJ *sj, Sint32 maxch) {
    PS2RNA rna;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    Sint32 prm[4];
    Sint32 ret[1];

    for (i = 0; i < 8; i++) {
        rna = &ps2rna_obj[i];
        if (rna->used == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    memset(rna, 0, sizeof(PS2RNA_OBJ));
    rna->maxch = maxch;
    for (i = 0; i < maxch; i++) {
        rna->psj[i] = ps2rna_get_psj();
        if (rna->psj[i] == 0) {
            printf("E1072601: not enough PSJ handle\n");
            for (k = 0; k < maxch; k++) {
                if (rna->psj[k] != 0) {
                    ps2rna_release_psj(rna->psj[k]);
                }
            }
            return 0;
        }
    }
    prm[0] = maxch;
    prm[1] = 0;
    for (i = 0; i < maxch; i++) {
        prm[i + 2] = (Sint32)rna->psj[i]->sjrmt;
    }
    rna->iophn = DTX_CallUrpc(8, prm, 4, ret, 1);
    if (rna->iophn == 0) {
        printf("E0100401: can't create PS2RNA of IOP\n");
        return 0;
    }
    for (i = 0; i < maxch; i++) {
        rna->dtr[i] = DTR_Create(sj[i], rna->psj[i]->sjuni);
        if (rna->dtr[i] == 0) {
            printf("E1072602: can't create DTR handle\n");
            for (j = 0; j < maxch; j++) {
                if (rna->dtr[j] != 0) {
                    DTR_Destroy(rna->dtr[j]);
                }
                if (rna->iophn != 0) {
                    prm[0] = rna->iophn;
                    DTX_CallUrpc(9, prm, 1, 0, 0);
                }
                if (rna->psj[j] != 0) {
                    ps2rna_release_psj(rna->psj[j]);
                }
            }
            return 0;
        }
    }
    for (i = 0; i < maxch; i++) {
        rna->sj[i] = sj[i];
    }
    rna->playsw = 0;
    rna->playsw_old = 0;
    rna->nch = maxch;
    rna->nch_old = maxch;
    rna->vol = 0;
    rna->vol_old = 0;
    for (i = 0; i < maxch; i++) {
        rna->pan[i] = 0;
        rna->f_40[i] = 0;
    }
    rna->transsw = 0;
    rna->f_49 = 1;
    rna->f_4c = 0;
    rna->f_50 = sj[0]->vtbl->GetNumData(sj[0], 1) + sj[0]->vtbl->GetNumData(sj[0], 0);
    rna->used = 1;
    return rna;
}
