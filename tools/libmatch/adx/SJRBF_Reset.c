typedef int s32;

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 rpos;
    s32 nfree;
    s32 ndata;
    s32 wpos;
    s32 unk1C;
    s32 bufsize;
} SJRBF_OBJ;

void SJRBF_Reset(SJRBF_OBJ *rbf) {
    rbf->rpos = 0;
    rbf->nfree = rbf->bufsize;
    rbf->ndata = 0;
    rbf->wpos = 0;
}
