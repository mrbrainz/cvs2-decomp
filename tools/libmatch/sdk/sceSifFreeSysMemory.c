/* scesifinitiopheap/sceSifFreeSysMemory ee-gcc2.9-991111 -O2 -G0 */
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);
extern int D_003F6500[];
extern int D_003F6540;
extern int D_003F6580[];
extern int _bind;

int sceSifFreeSysMemory(int addr)
{
    if (_bind < 0)
        return 0;
    D_003F6580[0] = addr;
    if (sceSifCallRpc(D_003F6500, 2, 0, D_003F6580, 4, &D_003F6540, 4, 0, 0) < 0)
        return -1;
    return D_003F6540;
}
