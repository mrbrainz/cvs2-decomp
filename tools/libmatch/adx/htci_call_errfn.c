/* htci_2FA770/htci_call_errfn — ee-gcc2.9-991111 -O2 -G0 */
void (*htg_ci_err_func)(void *obj, const char *msg, void *hn);
void *htg_ci_err_obj;

void htci_call_errfn(void *hn, const char *msg) {
    if (htg_ci_err_func != 0) {
        htg_ci_err_func(htg_ci_err_obj, msg, hn);
    }
}
