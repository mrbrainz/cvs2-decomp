typedef struct {
    int unk0;
    int unk4;
    int stat;
    int fd;
} HTCI_OBJ;

int sceIoctl(int fd, int cmd, void *arg);

int htci_is_one_excute(HTCI_OBJ *hndl) {
    if (sceIoctl(hndl->fd, 1, &hndl->stat) < 0) {
        return 0;
    }
    return (hndl->stat != 1);
}
