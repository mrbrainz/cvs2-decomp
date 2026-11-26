/* sceresetttyinit/fstat */
typedef int s32;
typedef long s64 __attribute__((mode(DI)));
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

s32 fstat(s32 unused_arg0, void *arg1) {
    M2C_FIELD(arg1, s64 *, 0x48) = 0;
    M2C_FIELD(arg1, s32 *, 4) = 0x2000;
    return 0;
}
