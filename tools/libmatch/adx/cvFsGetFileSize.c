/* cvfscallusrerrfn/cvFsGetFileSize ee-gcc2.9-991111 -O2 -G0 */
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
extern void getDevName(char *dev, char *fname, char *path);
extern CvFsIf *variousProc(char *dev, char *fname, char *path);
s32 cvFsGetFileSize(char *path)
{
    char dev[0x130];
    char fname[0x130];
    CvFsIf *dif;

    if (path == 0) {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        return 0;
    }
    getDevName(dev, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        return 0;
    }
    dif = variousProc(dev, fname, path);
    if (dif == 0) cvFsError("cvFsGetFileSize #3:device not found");
    if (dif->getFileSize == 0) {
        cvFsError("cvFsGetFileSize #4:vtbl error");
        return 0;
    }
    return dif->getFileSize(fname);
}
