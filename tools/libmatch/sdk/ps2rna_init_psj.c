/* ps2rna/ps2rna_init_psj ee-gcc2.9-991111 -O2 */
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

extern PSJ_OBJ ps2psj_obj[8];
extern Sint8 ps2psj_sjuni_eewk[8][0x100];
Sint32 ps2rna_max_voice;
Sint8 *ps2psj_iop_work0;
Sint8 *ps2psj_iop_work;
Sint32 ps2psj_iop_wksize;
Sint8 ps2psj_alloc_flag;

void *sceSifAllocIopHeap(Sint32 size);
int printf(const char *fmt, ...);
void *memset(void *dst, int c, unsigned int n);
void *SJUNI_CreateRmt(Sint32 mode, Sint8 *wk, Sint32 wksize);
SJ SJUNI_Create(Sint32 mode, Sint8 *wk, Sint32 wksize);
void *SJX_Create(SJ sj, void *sjrmt, Sint32 mode);

void ps2rna_init_psj(void) {
    Sint32 i;
    PSJ psj;
    Sint8 *wk;

    if (ps2psj_iop_work0 == 0) {
        ps2psj_iop_work0 = sceSifAllocIopHeap(ps2psj_iop_wksize + 0x40);
        ps2psj_iop_work = (Sint8 *)((Uint32)(ps2psj_iop_work0 + 0x40) & 0xFFFFFFC0);
        ps2psj_alloc_flag = 1;
    }
    memset(ps2psj_obj, 0, sizeof(ps2psj_obj));
    wk = ps2psj_iop_work;
    for (i = 0; i < ps2rna_max_voice; i++) {
        psj = &ps2psj_obj[i];
        psj->used = 0;
        if (((Uint32)wk & 0x3F) != 0) {
            printf("E0110101: ps2rna_init_psj wk size error\n");
            for (;;) {
            }
        }
        psj->sjrmt = SJUNI_CreateRmt(1, wk, 0x100);
        if (psj->sjrmt == 0) {
            printf("E0110102: ps2rna_init_psj: can't creat SJUNI_CreaetRmt\n");
            for (;;) {
            }
        }
        wk += 0x100;
        if (((Uint32)wk & 0x3F) != 0) {
            printf("E0110103: ps2rna_init_psj: wk size error\n");
            for (;;) {
            }
        }
        psj->sjuni = SJUNI_Create(1, ps2psj_sjuni_eewk[i], 0x100);
        if (psj->sjuni == 0) {
            printf("E0110104: ps2rna_init_psj: can't creat SJUNI_Creaet\n");
            for (;;) {
            }
        }
        psj->ck.data = wk;
        psj->ck.len = 0x4000;
        psj->sjuni->vtbl->PutChunk(psj->sjuni, 0, &psj->ck);
        wk += 0x4000;
        psj->sjx = SJX_Create(psj->sjuni, psj->sjrmt, 1);
        if (psj->sjx == 0) {
            printf("E0110105: ps2rna_init_psj: can't creat SJX_Create\n");
            for (;;) {
            }
        }
    }
}
