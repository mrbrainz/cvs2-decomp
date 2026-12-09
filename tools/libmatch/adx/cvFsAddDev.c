/* cvfscallusrerrfn/cvFsAddDev ee-gcc2.9-991111 -O2 -G0 */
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
extern char *volatile cvfs_build;
extern CvFsIf *addDevice(char *name, CvFsIf *(*getif)(void));
extern void cvFsCallUsrErrFn(s32 obj, char *msg);
void cvFsAddDev(char *name, CvFsIf *(*getif)(void), s32 unused)
{
    CvFsIf *dif;

    cvfs_build;
    if (name == 0) {
        cvFsError("cvFsAddDev #1:illegal device name");
        return;
    }
    if (getif == 0) {
        cvFsError("cvFsAddDev #2:illegal I/F func name");
        return;
    }
    dif = addDevice(name, getif);
    if (dif == 0) {
        cvFsError("cvFsAddDev #3:failed added a device");
        return;
    }
    if (dif->entryErrFunc != 0) dif->entryErrFunc(cvFsCallUsrErrFn, 0);
}
