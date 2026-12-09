/* adxm/ADXPS2_SetupThrd ee-gcc2.9-991111 -O2 */
typedef struct { int prio_lock; int prio_safe; int prio_vsync; int prio_main; } ADXPS2_TPRM;
typedef struct { int prio_lock; int prio_safe; int prio_vsync; int prio_main; int prio_mwidle; } ADXM_TPRM;
void ADXM_SetupThrd(ADXM_TPRM *tprm);
void ADXPS2_SetupThrd(ADXPS2_TPRM *tprm) {
    ADXM_TPRM prm;
    ADXM_TPRM *p;
    if (tprm != 0) {
        prm.prio_main = tprm->prio_main;
        prm.prio_lock = tprm->prio_lock;
        prm.prio_safe = tprm->prio_safe;
        prm.prio_vsync = tprm->prio_vsync;
        prm.prio_mwidle = 25;
        p = &prm;
    } else {
        p = 0;
    }
    ADXM_SetupThrd(p);
}
