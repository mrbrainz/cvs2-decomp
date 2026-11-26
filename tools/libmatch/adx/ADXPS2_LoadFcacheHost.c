/* adxps2_2F3558/ADXPS2_LoadFcacheHost — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int f_0; int f_4; int f_8; int f_c; } FC;
int htCiLoadFcache(int, int, int, int);
int ADXPS2_LoadFcacheHost(FC *p) {
    int ret;
    if (p != 0) {
        ret = htCiLoadFcache(p->f_0, p->f_8, p->f_c, p->f_4);
    } else {
        ret = htCiLoadFcache(0, 0, 0, 0);
    }
    return ret;
}