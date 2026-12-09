/* scecd/cdvd_exit ee-gcc2.9-991111+as2.96 -O2 -G0 */
void DIntr(void);
void EIntr(void);
int DeleteSema(int);
int SignalSema(int);
void sceSifRemoveCmdHandler(unsigned int);
extern int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern volatile int cb_semid;
extern int cb_thid;
extern volatile int sceCdCbfunc_num;
void cdvd_exit(void) {
    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(cb_semid);
    DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    EIntr();
}
