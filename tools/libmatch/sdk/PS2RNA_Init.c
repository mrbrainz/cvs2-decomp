/* ps2rna/PS2RNA_Init ee-gcc2.9-991111 -O2 */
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

volatile Sint32 ps2rna_build;
Sint32 ps2rna_init_cnt;
extern Sint8 ps2rna_ee_work[];
Sint8 *ps2rna_eewk;
Sint8 *ps2rna_iopwk;
Sint32 ps2rna_wklen;
void *ps2rna_dtx;

void SJRMT_Init(void);
void SJX_Init(void);
void DTX_Init(void);
void ps2rna_init_psj(void);
void *sceSifAllocIopHeap(Sint32 size);
int printf(const char *fmt, ...);
void *DTX_Create(Sint32 id, void *eewk, void *iopwk, Sint32 wklen);
void DTX_SetRcvCbf(void *dtx, void (*func)(void *obj, void *buf, Sint32 len), void *obj);
void DTX_SetSndCbf(void *dtx, void (*func)(void *obj, void *buf, Sint32 len), void *obj);
void ps2rna_rcvcbf(void *obj, void *buf, Sint32 len);
void ps2rna_sndcbf(void *obj, void *buf, Sint32 len);

void PS2RNA_Init(void) {
    ps2rna_build;
    if (ps2rna_init_cnt == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        ps2rna_init_psj();
        ps2rna_wklen = 0x880;
        ps2rna_eewk = (Sint8 *)((Uint32)(ps2rna_ee_work + 0x40) & 0xFFFFFFC0);
        if (ps2rna_iopwk == 0) {
            ps2rna_iopwk = sceSifAllocIopHeap(0x8D0);
            if (ps2rna_iopwk == 0) {
                printf("E0100301: PS2RNA_Init can't allocate IOP Heap\n");
                for (;;) {
                }
            }
        }
        ps2rna_iopwk = (Sint8 *)((Uint32)(ps2rna_iopwk + 0x40) & 0xFFFFFFC0);
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);
        if (ps2rna_dtx == 0) {
            printf("E0100302: PS2RNA_Init can't create DTX\n");
            for (;;) {
            }
        }
        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, 0);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, 0);
    }
    ps2rna_init_cnt++;
}
