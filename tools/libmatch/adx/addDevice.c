/* cvfscallusrerrfn/addDevice ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
typedef struct CvFsIf {
    void *execServer;
    void (*entryErrFunc)(void (*)(s32, char *), s32);
    s32 (*getFileSize)(char *);
    char pad0C[0x34];
    s32 (*isExistFile)(char *);
    char pad44[0xC];
    s32 (*makeDir)(char *);
    s32 (*removeDir)(char *);
} CvFsIf;
typedef struct { CvFsIf *dif; char name[12]; } CvFsDev;
typedef struct { CvFsIf *dif; void *hn; } CvFsHn;
extern CvFsDev D_0054FCD0[32];
extern CvFsHn D_0054FB90[40];
extern void cvFsError(char *msg);
extern u32 strlen(const char *s);
extern int strncmp(const char *a, const char *b, u32 n);
extern char *strcpy(char *d, const char *s);
extern void *memcpy(void *d, const void *s, u32 n);
extern void toUpperStr(char *s);
extern CvFsIf *getDevice(char *name);
CvFsIf *addDevice(char *name, CvFsIf *(*getif)(void))
{
    s32 i = 0;
    CvFsIf *dif;

    toUpperStr(name);
    dif = getif();
    if (getDevice(name) != 0) return dif;
    for (; i < 32; i++) {
        if (D_0054FCD0[i].name[0] == 0) break;
    }
    if (i == 32) return 0;
    D_0054FCD0[i].dif = dif;
    memcpy(D_0054FCD0[i].name, name, strlen(name) + 1);
    return dif;
}
