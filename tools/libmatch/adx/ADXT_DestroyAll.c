typedef struct {
    signed char used;
    char pad[0xA3];
} ADXT_OBJ;

extern ADXT_OBJ adxt_obj[8];
void ADXT_Destroy(ADXT_OBJ *adxt);

void ADXT_DestroyAll(void) {
    int i;
    ADXT_OBJ *adxt;

    for (i = 0; i < 8; i++) {
        adxt = &adxt_obj[i];
        if (adxt->used == 1) {
            ADXT_Destroy(adxt);
        }
    }
}
