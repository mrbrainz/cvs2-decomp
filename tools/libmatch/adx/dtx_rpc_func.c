/* dtx/dtx_rpc_func ee-gcc2.9-991111 -O2 */
typedef int (*URPC)(void *, void *, unsigned int);
extern URPC dtx_urpc_fn[64];
extern void *dtx_urpc_obj[64];
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
int DTX_Create(int, int, int, int);
void DTX_Destroy(int);

void *dtx_rpc_func(unsigned int fno, int *data, unsigned int size) {
    unsigned int id;

    SJCRS_Lock();
    switch (fno) {
    default:
        id = fno - 0x400;
        if (id < 64 && dtx_urpc_fn[id] != 0) {
            dtx_urpc_fn[id](dtx_urpc_obj[id], data, size / 4);
        }
        break;
    case 0:
    case 1:
        break;
    case 2:
        data[0] = DTX_Create(data[0], data[1], data[2], data[3]);
        break;
    case 3:
        DTX_Destroy(data[0]);
        break;
    }
    SJCRS_Unlock();
    return data;
}
