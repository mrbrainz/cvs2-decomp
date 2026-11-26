typedef int s32;

typedef struct {
    void (*ExecServer)(void);
} CvFsVtbl;

typedef struct {
    CvFsVtbl *vtbl;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} CvFsDevEntry;

extern CvFsDevEntry D_0054FCD0[];

void cvFsExecServer(void) {
    s32 i;
    CvFsDevEntry *dev = D_0054FCD0;

    for (i = 0; i < 32; i++, dev++) {
        if (dev->vtbl != 0 && dev->vtbl->ExecServer != 0) {
            dev->vtbl->ExecServer();
        }
    }
}
