/* adxm/adxm_SetupUsrIdleThrd ee-gcc2.9-991111 -O2 */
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
volatile int adxm_id_usridle;
volatile int adxm_id_mwidle;
int adxm_main_prio_def;
extern char adxm_stack_usridle[0x2000];
extern int _gp;
void adxm_usridle_proc(void);
int CreateThread(struct ThreadParam *tp);
int StartThread(int id, void *arg);
int ChangeThreadPriority(int id, int prio);
int adxm_SuspendThread(int id);

void adxm_SetupUsrIdleThrd(void) {
    struct ThreadParam tp;

    tp.entry = adxm_usridle_proc;
    tp.stack = adxm_stack_usridle;
    tp.stackSize = 0x2000;
    tp.initPriority = adxm_main_prio_def;
    tp.gpReg = &_gp;
    adxm_id_usridle = CreateThread(&tp);
    adxm_id_usridle;
    StartThread(adxm_id_usridle, 0);
    ChangeThreadPriority(adxm_id_usridle, adxm_save_tprm.f_18);
    adxm_SuspendThread(adxm_id_usridle);
    adxm_id_mwidle;
}
