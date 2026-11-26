/* htci_2FB1D0/htci_init_flist */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK htg_flist_tbl;

void htci_init_flist(void) {
    memset(&htg_flist_tbl, 0, 0x10);
}
