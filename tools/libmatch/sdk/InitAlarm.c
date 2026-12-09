/* disableintc/InitAlarm ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int u32;
typedef struct {
    int num;
    void *func;
} SYSENTRY;
extern SYSENTRY SysEntry[8];
extern u32 srcfile[];
extern u32 eenull[];
void setup(int, void *);
int Copy(void *, void *, u32);
void *GetEntryAddress(int);
void FlushCache(int);

void InitAlarm(void) {
    u32 i;

    if (!(*(volatile u32 *)0x10001810 & 0x100)) {
        setup(SysEntry[0].num, SysEntry[0].func);
        Copy((void *)0x80076000, srcfile, 0x740);
        Copy((void *)0x00082000, eenull, 0x28);
        FlushCache(0);
        FlushCache(2);
        setup(SysEntry[1].num, SysEntry[1].func);
        for (i = 2; i < 8; i++) {
            setup(SysEntry[i].num, GetEntryAddress(SysEntry[i].num));
        }
    }
}
