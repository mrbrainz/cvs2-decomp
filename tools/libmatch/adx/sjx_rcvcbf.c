/* sjx/sjx_rcvcbf — ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef short s16;
typedef int s32;

typedef struct sj_obj *SJ;
typedef struct {
    char pad[0x20];
    void (*PutChunk)(SJ sj, s32 dl, void *ck);
} SJ_VTBL;
struct sj_obj {
    SJ_VTBL *vtbl;
};

typedef struct {
    s16 pad0;
    s16 id;
    SJ sj;
} SJX_OBJ;

typedef struct {
    s8 flg;
    s8 lin;
    s16 id;
    SJX_OBJ *sjx;
    s32 ck[2];
} SJX_PKT;

typedef struct {
    s32 num;
    s32 pad[3];
    SJX_PKT pkt[1];
} SJX_BUF;

void SJCRS_Lock(void);
void SJCRS_Unlock(void);

void sjx_rcvcbf(void *unused, SJX_BUF *buf) {
    s32 i;
    s32 n;
    SJX_PKT *pkt;
    SJX_OBJ *sjx;
    SJ sj;

    if (buf == 0) {
        while (1) {
        }
    }
    n = buf->num;
    SJCRS_Lock();
    for (i = 0; i < n; i++) {
        pkt = &buf->pkt[i];
        if (pkt->flg == 0) {
            sjx = pkt->sjx;
            if (pkt->id == sjx->id) {
                sj = sjx->sj;
                sj->vtbl->PutChunk(sj, pkt->lin, pkt->ck);
            }
        }
    }
    SJCRS_Unlock();
}
