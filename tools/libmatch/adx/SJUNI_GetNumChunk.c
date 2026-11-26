/* sjuni/SJUNI_GetNumChunk — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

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

s32 SJUNI_GetNumChunk(SJUNI_OBJ *sju, s32 id) {
    SJUNI_NODE *node;
    s32 n;

    n = 0;
    for (node = sju->chain[id]; node != 0; node = node->next) {
        n++;
    }
    return n;
}
