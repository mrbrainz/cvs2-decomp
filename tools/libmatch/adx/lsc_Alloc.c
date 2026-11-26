typedef struct {
    signed char used;
    char pad[0x437];
} LSC_OBJ;

extern LSC_OBJ lsc_obj[8];

LSC_OBJ *lsc_Alloc(void) {
    int i;
    LSC_OBJ *lsc;

    lsc = 0;
    for (i = 0; i < 8; i++) {
        if (lsc_obj[i].used == 0) {
            lsc = &lsc_obj[i];
            break;
        }
    }
    return lsc;
}
