/* scesifinitiopheap/sceSifFreeIopHeap — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK sceSifFreeSysMemory();                      /* extern */

s32 sceSifFreeIopHeap(void) {
    return sceSifFreeSysMemory();
}
