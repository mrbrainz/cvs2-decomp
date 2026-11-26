/* sjuni/SJUNI_GetNumData — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;

typedef struct SJUNI_NODE {
    struct SJUNI_NODE *next;
    s32 pad4;
    s32 pad8;
    s32 len;
} SJUNI_NODE;

typedef struct {
    char pad0[0x18];
    SJUNI_NODE *chain[4];
    void (*errfunc)(void *obj, s32 err);
    void *errobj;
} SJUNI_OBJ;

s32 SJUNI_GetNumData(SJUNI_OBJ *sju, s32 id) {
    SJUNI_NODE *node;
    s32 nbyte;

    if ((u32)id >= 4) {
        if (sju->errfunc != 0) {
            sju->errfunc(sju->errobj, -3);
        }
        return 0;
    }
    nbyte = 0;
    for (node = sju->chain[id]; node != 0; node = node->next) {
        nbyte += node->len;
    }
    return nbyte;
}
