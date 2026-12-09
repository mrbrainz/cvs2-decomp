/* sjx/sjx_sndcbf ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef struct { char *data; s32 len; } SJCK;
typedef struct sj_obj *SJ;
typedef struct {
    char pad[0x18];
    void (*GetChunk)(SJ sj, s32 lin, s32 nbyte, SJCK *ck);
} SJ_VTBL;
struct sj_obj { SJ_VTBL *vtbl; };
typedef struct { s8 used; s8 pad; s16 id; SJ sj; s32 a; s32 lin; s32 rmt; } SJX_OBJ;
typedef struct { s8 flg; s8 lin; s16 id; s32 sjx; SJCK ck; } SJX_PKT;
typedef struct { s32 num; s32 pad[3]; SJX_PKT pkt[1]; } SJX_BUF;
extern SJX_OBJ sjx_obj[16];
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

void sjx_sndcbf(void *unused, SJX_BUF *buf) {
    SJCK ck;
    s32 n;
    s32 i;
    SJX_OBJ *sjx;
    SJX_PKT *pkt;
    SJ sj;
    SJX_PKT *pkts;

    pkts = buf->pkt;
    n = 0;
    SJCRS_Lock();
    for (i = 0; i < 16; i++) {
        sjx = &sjx_obj[i];
        if (sjx->used == 1) {
            for (;;) {
                if (n == 0x80) {
                    goto end;
                }
                sj = sjx->sj;
                sj->vtbl->GetChunk(sj, sjx->lin, 0x7FFFFFFF, &ck);
                if (ck.len == 0) {
                    break;
                }
                pkt = &pkts[n];
                pkt->flg = 0;
                pkt->sjx = sjx->rmt;
                pkt->lin = sjx->lin;
                pkt->ck = ck;
                pkt->id = sjx->id;
                n++;
            }
        }
    }
end:
    SJCRS_Unlock();
    buf->num = n;
}
