/* adxm/adxm_goto_svr_border ee-gcc2.9-991111 -O2 */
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
volatile int adxm_goto_border_flag;
extern const char D_003D7B58[];
int ChangeThreadPriority(int id, int prio);
int adxm_ResumeThread(int id);
void adxm_WakeupThread(int id);
int adxm_SuspendThread(int id);
void SVM_CallErr1(const char *msg);

void adxm_goto_svr_border(int id, int prio) {
    int i;

    if (id == 0) {
        return;
    }
    adxm_goto_border_flag = 1;
    ChangeThreadPriority(id, adxm_save_tprm.f_0);
    for (i = 0; i < 200000000; i++) {
        adxm_ResumeThread(id);
        adxm_WakeupThread(id);
        if (adxm_goto_border_flag == 0) {
            break;
        }
    }
    if (i == 200000000) {
        SVM_CallErr1(D_003D7B58);
    }
    ChangeThreadPriority(id, prio);
    if (id == 0) {
        return;
    }
    adxm_SuspendThread(id);
}
