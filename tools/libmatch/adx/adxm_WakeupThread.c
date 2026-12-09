/* adxm/adxm_WakeupThread ee-gcc2.9-991111 -O2 */
struct ThreadParam { int status; void *entry; void *stack; int stackSize; void *gpReg; int initPriority; int currentPriority; unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount; };
int ReferThreadStatus(int id, struct ThreadParam *tp);
int WakeupThread(int id);
void adxm_WakeupThread(int id) {
    struct ThreadParam tp;
    if (id != 0) {
        ReferThreadStatus(id, &tp);
        if (tp.status == 4 || tp.status == 12) {
            WakeupThread(id);
        }
    }
}
