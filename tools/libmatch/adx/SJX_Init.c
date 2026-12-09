/* sjx/SJX_Init ee-gcc2.9-991111 -O2 */
extern char sjx_ee_work[];
extern char D_003DA258[];
extern char D_003DA288[];
int sjx_init_cnt;
int sjx_iopwk;
int sjx_wklen;
int sjx_eewk;
int sjx_dtx;
void DTX_Init(void);
int sceSifAllocIopHeap(int);
int printf(const char *, ...);
int DTX_Create(int, int, int, int);
void DTX_SetRcvCbf(int, void *, int);
void DTX_SetSndCbf(int, void *, int);
void sjx_rcvcbf();
void sjx_sndcbf();
void SJX_Init(void) {
    if (sjx_init_cnt == 0) {
        DTX_Init();
        sjx_wklen = 0x880;
        sjx_eewk = ((unsigned int)sjx_ee_work + 0x40) & 0xFFFFFFC0;
        if (sjx_iopwk == 0) {
            sjx_iopwk = sceSifAllocIopHeap(0x8D0);
            if (sjx_iopwk == 0) {
                printf(D_003DA258);
                for (;;) {
                }
            }
        }
        sjx_iopwk = (sjx_iopwk + 0x40) & 0xFFFFFFC0;
        sjx_dtx = DTX_Create(0, sjx_eewk, sjx_iopwk, sjx_wklen);
        if (sjx_dtx == 0) {
            printf(D_003DA288);
            for (;;) {
            }
        }
        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, 0);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, 0);
    }
    sjx_init_cnt++;
}
