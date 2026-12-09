/* dvci_2F9D60/analysis_flist ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int fp; int size; } DVCI_FSTATE;
typedef struct { DVCI_FSTATE *tbl; int num; int nrec; int namelen; } DVCI_FLIST;
extern DVCI_FLIST dvg_flist_tbl;
void *memcpy(void *, const void *, unsigned int);
void dvci_to_large_to_yen(char *);
int analysis_flist(DVCI_FSTATE *tbl, char *buf, int nrec, int namelen) {
    int cnt = 0;
    int pos;
    int start = 0;
    int len;
    char *dst;
    for (pos = 0; buf[pos] != 0; pos++) {
        if (buf[pos] == '\n' || buf[pos] == 0) {
            len = pos - start;
            if (buf[pos - 1] == '\r') {
                buf[pos - 1] = 0;
            }
            dst = (char *)tbl + (nrec * 8 + (namelen * cnt + cnt));
            memcpy(dst, buf + start, len);
            cnt++;
            dvci_to_large_to_yen(dst);
            start = pos + 1;
            if (cnt == nrec) {
                break;
            }
        }
    }
    if (dvg_flist_tbl.tbl == 0) {
        dvg_flist_tbl.tbl = tbl;
        dvg_flist_tbl.namelen = namelen;
        dvg_flist_tbl.nrec = nrec;
        dvg_flist_tbl.num = cnt;
    }
    return cnt;
}
