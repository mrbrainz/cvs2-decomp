typedef int s32;
#define NULL 0

typedef struct {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
} ARG0_T;
s32 dvCiLoadFcache(s32, s32, s32, s32);             /* extern */

s32 ADXPS2_LoadFcacheDvd(ARG0_T *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (arg0 != NULL) {
        var_s0 = dvCiLoadFcache(arg0->f_0, arg0->f_8, arg0->f_c, arg0->f_4);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return var_s0;
}
