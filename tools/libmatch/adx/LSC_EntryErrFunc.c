/* lsc_2FC6C8/LSC_EntryErrFunc — ee-gcc2.9-991111 -O2 */
void *lsc_err_func;
void *lsc_err_obj;
void LSC_EntryErrFunc(void *fn, void *obj) {
    if (fn == 0) {
        lsc_err_func = 0;
        lsc_err_obj = 0;
    } else {
        lsc_err_func = fn;
        lsc_err_obj = obj;
    }
}
