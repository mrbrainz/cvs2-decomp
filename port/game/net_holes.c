/* P172: host bodies for CS_Network_init, nwInit_WorkReset (and nwInit_WorkSoftReset, P157) (matched in library-classed src/lobby.c,
   not linked in the game-TU slice), so the offline network/profile state matches the PS2 on boot:
   CS_net_vsconf, CS_net_rule, Sys+0x54 (via net_rule_set) and tmp_age (via nwInit_UserProfile). */
#include <stdint.h>
#include <string.h>

extern void get_net_vsconf(void *arg0);
extern int32_t net_rule_set(void *arg0);
extern int32_t nwInit_UserProfile(void);

extern uint8_t VS_GAME_PARAM[];
extern uint8_t BATTLE_DATA[];
extern int8_t DialType;
extern uint8_t Friend_data[];
extern uint8_t GAISENTelNo[];
extern char *VersionNo;
extern int8_t outline_flag;
extern int8_t reguration_read_num;
extern uint8_t reguration_tag_buffer[];
extern uint8_t reguration_text_buffer[];
extern char game_version_now[];

__attribute__((weak)) void CS_Network_init(void) {
    get_net_vsconf((void *)VS_GAME_PARAM);
    net_rule_set((void *)BATTLE_DATA);
}

/* P157: nwInit_WorkSoftReset (src/lobby.c), run on EXIT to the title (training, frame 4170) */
extern int8_t net_cut_r_no;
extern int8_t kbd[8];
__attribute__((weak)) void nwInit_WorkSoftReset(void) {
    net_cut_r_no = 0;
    kbd[2] = 0;
}

__attribute__((weak)) void nwInit_WorkReset(void) {
    nwInit_UserProfile();
    reguration_read_num = 0;
    memset(reguration_tag_buffer, 0, 0x500);
    memset(reguration_text_buffer, 0, 0x1E00);
    memset(GAISENTelNo, 0, 5);
    DialType = 0;
    outline_flag = 0;
    memset(Friend_data, 0, 0x640);
    memset(game_version_now, 0, 8);
    strcpy(game_version_now, VersionNo);
}
