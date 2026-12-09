/* sjx/SJX_Reset ee-gcc2.9-991111 -O2 -G0 */
typedef struct { signed char used; signed char pad; short id; void *sj; int a; int b; int rmt; } SJX_OBJ;
int DTX_CallUrpc(int, int *, int, int *, int);
void SJX_Reset(SJX_OBJ *sjx) {
    int arg[4];
    sjx->id++;
    arg[0] = sjx->rmt;
    arg[1] = sjx->id;
    DTX_CallUrpc(2, arg, 2, 0, 0);
}
