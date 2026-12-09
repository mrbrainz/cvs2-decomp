/* dvci_2F9D60/load_flist ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
typedef struct { unsigned char trycount; unsigned char spindlctrl; unsigned char datapattern; unsigned char pad; } sceCdRMode;
extern char D_003D96D8[];
extern char dvg_fpath[];
int strcasecmp(const char *, const char *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int htci_load_flist(char *, void *);
void dvci_conv_fname(char *, char *);
int sceCdSearchFile(sceCdlFILE *, const char *);
int sceCdRead(unsigned int, unsigned int, void *, sceCdRMode *);
int sceCdSync(int);
int load_flist(char *fname, void *buf) {
    sceCdlFILE fp;
    sceCdRMode mode;
    char hd[8];
    memcpy(hd, fname, 5);
    hd[4] = 0;
    if (strcasecmp(hd, D_003D96D8) == 0) {
        return htci_load_flist(fname + 4, buf);
    }
    memset(dvg_fpath, 0, 0x80);
    dvci_conv_fname(fname, dvg_fpath);
    if (sceCdSearchFile(&fp, dvg_fpath) == 0) {
        return 0;
    }
    mode.trycount = 0;
    mode.spindlctrl = 1;
    mode.datapattern = 0;
    mode.pad = 0;
    if (sceCdRead(fp.lsn, 2, buf, &mode) == 0) {
        return 0;
    }
    sceCdSync(0);
    return 1;
}
