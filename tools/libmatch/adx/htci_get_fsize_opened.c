/* htci_2FA770/htci_get_fsize_opened ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char phase;
    int unk4;
    int unk8;
    int fd;
    int fsize;
    int fsct;
    int pos;
    void *buf;
    int nsct;
} HTCI_OBJ;
typedef HTCI_OBJ *HTCI;
typedef struct {
    int fd;
    int size;
} FSTATE;
extern HTCI_OBJ htg_ci_obj[13];
void htci_wait_by_fd(int);
int sceLseek(int, int, int);

int htci_get_fsize_opened(int fd)
{
    int size;

    htci_wait_by_fd(fd);
    if (sceLseek(fd, 0, 0) < 0)
        return 0;
    htci_wait_by_fd(fd);
    size = sceLseek(fd, 0, 2);
    if (size < 0)
        size = 0;
    return size;
}
