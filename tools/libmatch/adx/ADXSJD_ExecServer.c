typedef signed char Sint8;
typedef int Sint32;

typedef struct {
    Sint8 used;
    char pad[0x9B];
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

extern ADXSJD_OBJ adxsjd_obj[8];
void ADXSJD_ExecHndl(ADXSJD sjd);

void ADXSJD_ExecServer(void) {
    Sint32 no;
    ADXSJD sjd;

    for (no = 0; no < 8; no++) {
        sjd = &adxsjd_obj[no];
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}
