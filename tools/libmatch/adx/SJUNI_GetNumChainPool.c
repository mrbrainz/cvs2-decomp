/* sjuni/SJUNI_GetNumChainPool — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct SJUNI_NODE {
    struct SJUNI_NODE *next;
    s32 pad4;
    s32 pad8;
    s32 len;
} SJUNI_NODE;

typedef struct {
    char pad0[0x14];
    SJUNI_NODE *pool;
} SJUNI_OBJ;

s32 SJUNI_GetNumChainPool(SJUNI_OBJ *sju) {
    SJUNI_NODE *node;
    s32 n;

    n = 0;
    for (node = sju->pool; node != 0; node = node->next) {
        n++;
    }
    return n;
}
