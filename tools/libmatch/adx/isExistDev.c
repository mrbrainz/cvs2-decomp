/* cvfscallusrerrfn/isExistDev — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char name[16];
} CvFsDevName;

extern CvFsDevName D_0054FCD4[];
s32 strncmp(const char *s1, const char *s2, s32 n);

s32 isExistDev(const char *name, s32 len) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (strncmp(name, D_0054FCD4[i].name, len) == 0) {
            return 1;
        }
    }
    return 0;
}
