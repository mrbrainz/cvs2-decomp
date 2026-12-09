/* cvfscallusrerrfn/cvFsGetFileSizeEx ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
typedef struct CvFsVolArg {
    char *cur;
    char *name;
    void *info;
    s32 unkC;
    s32 unk10;
} CvFsVolArg;
typedef struct CvFsIf {
    void *execServer;
    void (*entryErrFunc)(void (*)(s32, char *), s32);
    s32 (*getFileSize)(char *);
    s32 unkC;
    void *(*open)(char *, void *, s32);
    void (*close)(void *);
    char pad18[0x24];
    s32 (*changeDir)(char *);
    s32 (*isExistFile)(char *);
    s32 (*getNumFiles)(void);
    s32 (*loadDirInfo)(char *, void *, s32);
    s32 unk4C;
    s32 (*makeDir)(char *);
    s32 (*removeDir)(char *);
    s32 (*deleteFile)(char *);
    s32 (*getFileSizeEx)(char *, s32);
    s32 (*optFn1)(CvFsVolArg *, s32, s32, s32);
} CvFsIf;
typedef struct { CvFsIf *dif; char name[12]; } CvFsDev;
typedef struct { CvFsIf *dif; void *hn; } CvFsHn;
extern CvFsDev D_0054FCD0[32];
extern CvFsHn D_0054FB90[40];
extern char D_0054FED0[];
extern char *volatile cvfs_build;
extern volatile s32 cvfs_init_cnt;
extern void cvFsError(const char *msg);
extern u32 strlen(const char *s);
extern int strncmp(const char *a, const char *b, u32 n);
extern void *memset(void *d, int c, u32 n);
extern void getDevName(char *dev, char *fname, char *path);
extern void getDefDev(char *dev);
extern void addDevName(char *dev, char *fname);
extern s32 isNeedDevName(char *dev);
extern CvFsIf *getDevice(char *dev);
extern CvFsIf *variousProc(char *dev, char *fname, char *path);
extern CvFsHn *allocCvFsHn(void);
extern void releaseCvFsHn(CvFsHn *hn);
extern const char D_003D8A78[];
extern const char D_003D8AD0[];
extern const char D_003D8AF8[];
s32 cvFsGetFileSizeEx(char *path, s32 arg1)
{
    char dev[0x130];
    char fname[0x130];
    CvFsIf *dif;

    if (path == 0) {
        cvFsError(D_003D8A78);
        return 0;
    }
    getDevName(dev, fname, path);
    if (fname[0] == 0) {
        cvFsError(D_003D8A78);
        return 0;
    }
    dif = variousProc(dev, fname, path);
    if (dif == 0) cvFsError(D_003D8AD0);
    if (dif->getFileSizeEx == 0) {
        cvFsError(D_003D8AF8);
        return 0;
    }
    return dif->getFileSizeEx(fname, arg1);
}
