/* request/sceSifRpcLoop — ee-gcc2.9-991111 -O2 -G0 */
void *sceSifGetNextRequest(void *);
void sceSifExecRequest(void *);
int SleepThread(void);
void sceSifRpcLoop(void *qd) {
    void *rd;
    while (1) {
        while ((rd = sceSifGetNextRequest(qd)) != 0) sceSifExecRequest(rd);
        SleepThread();
    }
}
