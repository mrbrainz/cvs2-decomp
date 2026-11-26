typedef struct {
    int pad0;
    signed char used;
    char pad5[0x2B];
} SJUNI_OBJ;

void *memset(void *, int, unsigned int);

void SJUNI_Destroy(SJUNI_OBJ *sju) {
    if (sju != 0) {
        memset(sju, 0, sizeof(SJUNI_OBJ));
        sju->used = 0;
    }
}
