/* htci_2FA770/htCiStopTr — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char pad0[2]; signed char stat; char pad3; int pad4; int x8; int fd; } HtCi;
extern char D_003D9A28[];
void htci_call_errfn(void *, const char *);
void htci_wait(void);
int sceIoctl(int, int, void *);
void htCiStopTr(HtCi *h) {
    int i;
    if (h == 0) { htci_call_errfn(0, D_003D9A28); return; }
    if (h->stat == 0) return;
    if (h->stat == 2 && h->x8 == 1) {
        for (i = 0; i < 20; i++) {
            sceIoctl(h->fd, 1, &h->x8);
            if (h->x8 == 0) break;
            htci_wait();
        }
    }
    h->stat = 0;
}
