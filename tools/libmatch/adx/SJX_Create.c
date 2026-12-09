/* sjx/SJX_Create ee-gcc2.9-991111 -O2 -G0 */
typedef struct { signed char used; signed char pad; short id; void *sj; void * a; int b; int rmt; } SJX_OBJ;
int DTX_CallUrpc(int, int *, int, int *, int);
extern SJX_OBJ sjx_obj[16];
extern char D_003DA2B0[];
void *memset(void *, int, unsigned int);
int printf(const char *, ...);
SJX_OBJ *SJX_Create(void *sj, void * a, int b) {
    int arg[4];
    int i;
    SJX_OBJ *sjx;
    for (i = 0; i < 16; i++) {
        sjx = &sjx_obj[i];
        if (sjx->used == 0) break;
    }
    if (i == 16) {
        return 0;
    }
    memset(sjx, 0, sizeof(SJX_OBJ));
    sjx->b = b;
    sjx->sj = sj;
    sjx->a = a;
    arg[0] = (int)sj;
    arg[1] = (int)a;
    arg[2] = (int)b;
    arg[3] = (int)sjx;
    sjx->rmt = DTX_CallUrpc(0, arg, 4, arg, 1);
    if (sjx->rmt == 0) {
        printf(D_003DA2B0);
        return 0;
    }
    sjx->used = 1;
    return sjx;
}
