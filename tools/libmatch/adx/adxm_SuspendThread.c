/* adxm/adxm_SuspendThread ee-gcc2.9-991111 -O2 */
struct ThreadParam { int status; void *entry; void *stack; int stackSize; void *gpReg; int initPriority; int currentPriority; unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount; };
int ReferThreadStatus(int id, struct ThreadParam *tp);
int SuspendThread(int id);
int adxm_SuspendThread(int id) {
    struct ThreadParam tp;
    int ret = 0;
    if (id != 0) {
        ReferThreadStatus(id, &tp);
        if (tp.status != 8 && tp.status != 12) {
            ret = SuspendThread(id);
        }
    }
    return ret;
}
