/* adxm/ADXM_SetupThrdEx ee-gcc2.9-991111 -O2 */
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
typedef struct {
    int f_0;
    int f_4;
    int f_8;
    int f_c;
    int f_10;
    int f_14;
    int f_18;
} ADXM_USR_TPRM;

int adxm_init_level;
volatile int adxps2_build;
volatile int adxm_id_main;
int adxm_main_prio_def;
int adxm_init_ex;

int GetThreadId(void);
int ReferThreadStatus(int id, struct ThreadParam *tp);
int ChangeThreadPriority(int id, int prio);
void SVM_Init(void);
void SVM_SetCbLock(void (*func)(void), void *obj);
void SVM_SetCbUnlock(void (*func)(void), void *obj);
void SVM_SetCbBdr(int id, void (*func)(void), void *obj);
void adxm_lock_002F06D0(void);
void adxm_unlock_002F0750(void);
void adxm_SetupSafeThrd(void);
void adxm_SetupVsyncThrd(void);
void adxm_SetupMwIdleThrd(void);
void adxm_goto_mwidle_border(void);
void adxm_SetupUsrVsyncThrd(void);
void adxm_SetupUsrIdleThrd(void);
void adxm_goto_usridle_border(void);

void ADXM_SetupThrdEx(ADXM_USR_TPRM *prm) {
    struct ThreadParam tp;

    adxps2_build;
    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(adxm_lock_002F06D0, 0);
        SVM_SetCbUnlock(adxm_unlock_002F0750, 0);
        if (prm == 0) {
            adxm_save_tprm.f_10 = 24;
            adxm_save_tprm.f_0 = 1;
            adxm_save_tprm.f_4 = 8;
            adxm_save_tprm.f_8 = 15;
            adxm_save_tprm.f_c = 16;
            adxm_save_tprm.f_14 = 25;
            adxm_save_tprm.f_18 = 26;
        } else {
            adxm_save_tprm.f_10 = prm->f_10;
            adxm_save_tprm.f_0 = prm->f_0;
            adxm_save_tprm.f_4 = prm->f_4;
            adxm_save_tprm.f_8 = prm->f_8;
            adxm_save_tprm.f_c = prm->f_c;
            adxm_save_tprm.f_14 = prm->f_14;
            adxm_save_tprm.f_18 = prm->f_18;
        }
        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &tp);
        adxm_main_prio_def = tp.currentPriority;
        adxm_SetupSafeThrd();
        adxm_SetupUsrVsyncThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupMwIdleThrd();
        adxm_SetupUsrIdleThrd();
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm.f_10);
        SVM_SetCbBdr(5, adxm_goto_mwidle_border, 0);
        SVM_SetCbBdr(6, adxm_goto_usridle_border, 0);
        adxm_init_ex = 1;
    }
    adxm_init_level++;
}
