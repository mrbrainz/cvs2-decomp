/* lsc_2FBDE0/LSC_EntryChgStatFunc — ee-gcc2.9-991111 -O2 */
void *lsc_stat_func;
void *lsc_stat_obj1;
void *lsc_stat_obj2;

void LSC_EntryChgStatFunc(void *fn, void *obj1, void *obj2) {
    if (fn == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj1 = 0;
        lsc_stat_obj2 = 0;
    } else {
        lsc_stat_func = fn;
        lsc_stat_obj1 = obj1;
        lsc_stat_obj2 = obj2;
    }
}
