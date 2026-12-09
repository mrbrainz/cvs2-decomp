/* ps2rna/ps2rna_sndcbf ee-gcc2.9-991111 -O2 -G0 */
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
    void *iophn;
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

typedef struct {
    Sint16 id;
    void *hn;
    Sint32 prm0;
    Sint32 prm1;
} PS2RNA_CMD;
typedef struct {
    Sint32 ncmd;
    Sint32 f_4[3];
    PS2RNA_CMD cmd[128];
} PS2RNA_SBUF;

extern PS2RNA_OBJ ps2rna_obj[8];
extern Sint32 ps2rna_dbtbl[];

void ps2rna_sndcbf(void *obj, PS2RNA_SBUF *buf) {
    PS2RNA rna;
    Sint32 i;
    PS2RNA_CMD *cmd;
    Sint32 n;

    n = 0;
    cmd = buf->cmd;
    for (i = 0; i < 8; i++) {
        rna = &ps2rna_obj[i];
        if (rna->used == 1) {
            if (n == 128) {
                goto end;
            }
            if (rna->playsw != rna->playsw_old) {
                cmd[n].id = 2;
                cmd[n].hn = rna->iophn;
                cmd[n].prm0 = rna->playsw;
                n++;
                rna->playsw_old = rna->playsw;
            }
            if (n == 128) {
                goto end;
            }
            if (rna->nch != rna->nch_old) {
                cmd[n].id = 3;
                cmd[n].hn = rna->iophn;
                cmd[n].prm0 = rna->nch;
                n++;
                rna->nch_old = rna->nch;
            }
            if (n == 128) {
                goto end;
            }
            if (rna->sfreq != rna->sfreq_old) {
                cmd[n].id = 4;
                cmd[n].hn = rna->iophn;
                cmd[n].prm0 = rna->sfreq;
                n++;
                rna->sfreq_old = rna->sfreq;
            }
            if (n == 128) {
                goto end;
            }
            if (rna->vol != rna->vol_old) {
                cmd[n].prm1 = ps2rna_dbtbl[-rna->vol];
                cmd[n].prm0 = 0;
                cmd[n].hn = rna->iophn;
                cmd[n].id = 5;
                n++;
                rna->vol_old = rna->vol;
            }
            if (n == 128) {
                goto end;
            }
        }
    }
end:
    buf->ncmd = n;
}
