/* dtx/dtx_svr_proc ee-gcc2.9-991111 -O2 */
typedef struct QD { int key, active; void *link, *start, *end; struct QD *next; } QD;
int dtx_rpc_id;
volatile int dtx_proc_init_flag;
extern int dtx_sd[17], dtx_svrbuf[64];
int GetThreadId(void);
void sceSifSetRpcQueue(QD *, int);
void sceSifRegisterRpc(void *, unsigned int, void *(*)(unsigned int, void *, int), void *, void *, void *, QD *);
void sceSifRpcLoop(QD *);
void *dtx_rpc_func(unsigned int, void *, int);

int dtx_svr_proc(void) {
    QD qd;
    QD qd2;

    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd2, GetThreadId());
    sceSifRegisterRpc(dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&qd);
    return 0;
}
