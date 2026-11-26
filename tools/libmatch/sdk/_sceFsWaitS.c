extern int _fs_semid;
void _sceFsSemInit(void);
int WaitSema(int);

int _sceFsWaitS(void) {
    _sceFsSemInit();
    WaitSema(_fs_semid);
    return 0;
}
