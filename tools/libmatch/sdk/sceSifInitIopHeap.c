/* scesifinitiopheap/sceSifInitIopHeap ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int pad[9]; void *serve; int pad2[6]; } ClientData;
extern ClientData D_003F6500;
extern int _bind;
int sceSifBindRpc(ClientData *, unsigned int, unsigned int);

int sceSifInitIopHeap(void) {
    int i;

    while (1) {
        if (sceSifBindRpc(&D_003F6500, 0x80000003, 0) < 0) {
            return -1;
        }
        if (D_003F6500.serve != 0) {
            _bind = 0;
            break;
        }
        i = 0x100000;
        while (i--) {
        }
    }
    return 0;
}
