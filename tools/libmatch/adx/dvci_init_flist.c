/* dvci_2F9D60/dvci_init_flist */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK dvg_flist_tbl;

void dvci_init_flist(void) {
    memset(&dvg_flist_tbl, 0, 0x10);
}
