/* scesifinitiopheap/sceSifAllocIopHeap ee-gcc2.9-991111 -O2 -G0 */
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);
extern int D_003F6500[];
extern int D_003F6540;
extern int D_003F6580[];
extern int _bind;

int sceSifAllocIopHeap(int size)
{
    if (_bind < 0)
        return 0;
    D_003F6580[0] = size;
    if (sceSifCallRpc(D_003F6500, 1, 0, D_003F6580, 4, &D_003F6540, 4, 0, 0) < 0)
        return 0;
    return D_003F6540;
}
