/* dvci_2F9D60/search_fstate ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
typedef struct { int fp; int size; } DVCI_FSTATE;
typedef struct { DVCI_FSTATE *tbl; int num; int nrec; int namelen; } DVCI_FLIST;
extern DVCI_FLIST dvg_flist_tbl;
extern char dvg_fpath[];
extern char D_003D96E0[];
extern char D_003D96F8[];
extern char D_003D9710[];
extern char D_003D9728[];
int printf(const char *, ...);
void dvci_conv_fname(char *, char *);
int sceCdSearchFile(sceCdlFILE *, const char *);
int search_fstate(DVCI_FSTATE *tbl, int num) {
    sceCdlFILE fp;
    int i;
    int ok = 0;
    int ng = 0;
    DVCI_FSTATE *ent;
    char *name;
    for (i = 0; i < num; i++) {
        ent = &tbl[i];
        name = (char *)tbl + (dvg_flist_tbl.nrec * 8 + (dvg_flist_tbl.namelen * i + i));
        if (name[0] != 0) {
            dvci_conv_fname(name, dvg_fpath);
            if (sceCdSearchFile(&fp, dvg_fpath) == 1) {
                ent->fp = fp.lsn;
                ent->size = fp.size;
                ok++;
                printf(D_003D96E0, name);
            } else {
                ng++;
                printf(D_003D96F8, name);
            }
        }
    }
    printf(D_003D9710, ok);
    if (ng > 0) {
        printf(D_003D9728, '\n');
    }
    return ok;
}
