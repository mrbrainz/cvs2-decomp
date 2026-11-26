typedef struct {
    int pad0;
    int used;
    char pad8[0x1C];
} SJMEM_OBJ;

void *memset(void *, int, unsigned int);

void SJMEM_Destroy(SJMEM_OBJ *sjm) {
    if (sjm != 0) {
        memset(sjm, 0, sizeof(SJMEM_OBJ));
        sjm->used = 0;
    }
}
