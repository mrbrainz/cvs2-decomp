/* dvci_2F9568/dvci_call_errfn — ee-gcc2.9-991111 -O2 -G0 */
void (*dvg_ci_err_func)(void *obj, const char *msg, void *hn);
void *dvg_ci_err_obj;

void dvci_call_errfn(void *hn, const char *msg) {
    if (dvg_ci_err_func != 0) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, hn);
    }
}
