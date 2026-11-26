/* svm/SVM_CallErr2 — ee-gcc2.9-991111 -O2 */
extern char *strncpy(char *, const char *, unsigned int);
extern char *strncat(char *, const char *, unsigned int);
extern char svmerr_msg[];
void (*D_003F2668)(void *, const char *);
void *volatile D_003F266C;

void SVM_CallErr2(const char *msg1, const char *msg2) {
    strncpy(svmerr_msg, msg1, 0xFF);
    strncat(svmerr_msg, msg2, 0xFF);
    if (D_003F2668 != 0) {
        D_003F2668(D_003F266C, svmerr_msg);
    }
}
