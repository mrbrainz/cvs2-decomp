/* adxm/adxm_lock_002F06D0 ee-gcc2.9-991111 -O2 */
struct ThreadParam { int status; void *entry; void *stack; int stackSize; void *gpReg; int initPriority; int currentPriority; unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount; };
typedef struct {
    int f_0;
    int f_4;
    int f_8;
    int f_c;
    int f_10;
    int f_14;
    int f_18;
} ADXM_TPRM;
extern ADXM_TPRM adxm_save_tprm;
int adxm_lock_level;
volatile int adxm_id_safe;
int adxm_cur_prio;
int adxm_cur_tid;
int GetThreadId(void);
int ReferThreadStatus(int id, struct ThreadParam *tp);
int ChangeThreadPriority(int id, int prio);
int adxm_ResumeThread(int id);

void adxm_lock_002F06D0(void) {
    struct ThreadParam tp;
    int tid;

    if (adxm_lock_level == 0) {
        tid = GetThreadId();
        ReferThreadStatus(tid, &tp);
        ChangeThreadPriority(tid, adxm_save_tprm.f_0);
        adxm_cur_prio = tp.currentPriority;
        adxm_cur_tid = tid;
        if (adxm_id_safe != 0) {
            adxm_ResumeThread(adxm_id_safe);
            adxm_id_safe;
        }
    }
    adxm_lock_level++;
}
