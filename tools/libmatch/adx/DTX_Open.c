/* dtx/DTX_Open */
typedef unsigned int u32;
#define NULL 0

typedef struct { char b[0x44]; } REC_dtx_clnt;
extern REC_dtx_clnt dtx_clnt[];

void *DTX_Open(u32 arg0) {
    if (arg0 >= 8U) {
        return NULL;
    }
    return &dtx_clnt[arg0];
}
