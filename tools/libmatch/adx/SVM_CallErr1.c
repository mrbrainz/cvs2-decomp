/* svm/SVM_CallErr1 — ee-gcc2.9-991111 -O2 */
extern char *strncpy(char *, const char *, unsigned int);
extern char svmerr_msg[];
void (*D_003F2668)(void *, const char *);
void *volatile D_003F266C;

void SVM_CallErr1(const char *msg) {
    strncpy(svmerr_msg, msg, 0xFF);
    if (D_003F2668 != 0) {
        D_003F2668(D_003F266C, svmerr_msg);
    }
}
