typedef struct {
    int pad0[3];
    int ndat;
    int nfree;
    int pad1[5];
    void (*errfunc)(void *obj, int errcode);
    void *errobj;
} SJRBF_OBJ;

int SJRBF_GetNumData(SJRBF_OBJ *rbf, int id) {
    if (id == 1) {
        return rbf->ndat;
    } else if (id == 0) {
        return rbf->nfree;
    } else {
        if (rbf->errfunc != 0) {
            (*rbf->errfunc)(rbf->errobj, -3);
        }
        return 0;
    }
}
