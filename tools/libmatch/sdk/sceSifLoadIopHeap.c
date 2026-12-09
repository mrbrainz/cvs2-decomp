/* scesifinitiopheap/sceSifLoadIopHeap ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int pad[9]; void *serve; int pad2[6]; } ClientData;
typedef struct { void *addr; char name[252]; } LoadArg;
extern ClientData D_003F6500;
extern int D_003F6540;
extern LoadArg D_003F65C0;
extern int _bind;
int sceSifCallRpc(ClientData *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);

int sceSifLoadIopHeap(const char *fname, void *addr) {
    int i;

    if (_bind < 0) {
        return 0;
    }
    for (i = 0; i < 252; i++) {
        if ((D_003F65C0.name[i] = fname[i]) == 0) {
            break;
        }
    }
    if (i == 252) {
        i = 251;
        D_003F65C0.name[251] = 0;
    }
    D_003F65C0.addr = addr;
    D_003F65C0.name[251] = 0;
    if (sceSifCallRpc(&D_003F6500, 3, 0, &D_003F65C0, i + 5, &D_003F6540, 4, 0, 0) < 0) {
        return -1;
    }
    return D_003F6540;
}
