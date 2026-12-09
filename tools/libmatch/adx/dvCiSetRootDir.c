/* dvci_2F9D60/dvCiSetRootDir ee-gcc2.9-991111 -O2 -G0 */
extern char dvg_ci_root_dir[];
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strlen(const char *);
void dvCiSetRootDir(char *dir) {
    char c;
    if (dir == 0) {
        dvg_ci_root_dir[0] = 0;
        return;
    }
    if (dir[0] != '/' && dir[0] != '\\') {
        strcpy(dvg_ci_root_dir, "\\");
    } else {
        dvg_ci_root_dir[0] = 0;
    }
    strcat(dvg_ci_root_dir, dir);
    c = dir[strlen(dir) - 1];
    if (c == '/' || c == '\\') {
        dvg_ci_root_dir[strlen(dvg_ci_root_dir) - 1] = 0;
    }
}
