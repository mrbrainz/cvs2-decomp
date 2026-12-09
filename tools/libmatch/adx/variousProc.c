/* cvfscallusrerrfn/variousProc ee-gcc2.9-991111 -O2 -G0 */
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
extern void getDefDev(char *dev);
extern void addDevName(char *dev, char *fname);
extern CvFsIf *getDevice(char *name);
CvFsIf *variousProc(char *dev, char *fname, char *path)
{
    CvFsIf *dif;

    if (dev[0] == 0) {
        getDefDev(dev);
        if (dev[0] == 0) return 0;
    }
    addDevName(dev, fname);
    dif = getDevice(dev);
    if (dif == 0) {
        getDefDev(dev);
        dif = getDevice(dev);
        if (dif == 0) return 0;
        strcpy(fname, path);
    }
    return dif;
}
