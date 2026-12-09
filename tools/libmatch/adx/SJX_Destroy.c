/* sjx/SJX_Destroy ee-gcc2.9-991111 -O2 -G0 */
typedef struct { signed char used; signed char pad; short id; void *sj; int a; int b; int rmt; } SJX_OBJ;
int DTX_CallUrpc(int, int *, int, int *, int);
void SJX_Destroy(SJX_OBJ *sjx) {
    int arg[4];
    arg[0] = sjx->rmt;
    DTX_CallUrpc(1, arg, 1, 0, 0);
    sjx->used = 0;
}
