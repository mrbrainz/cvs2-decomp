/* State update before player_move in game_move_sub (0x193D98..0x193DF4).
   Countdown only: no player calls, gate snapshots, work chains, or frame step. */
#include "common.h"
#include "plw.h"

void port_game_move_countdown(SYS *sys) {
    u8 *gate = (u8 *)&sys->unk_03B[0xE9]; /* SYS+0x124 */
    u8 *count = (u8 *)&sys->unk_125;
    u8 *phase = (u8 *)&sys->unk_126[0];

    *gate = 0;
    if (*count == 0) return;
    /* Unsigned byte stores explicitly reproduce sb truncation, including 0 -> 255. */
    *phase = (u8)(*phase - 1);
    if (*phase != 0) {
        *gate = 1;
    } else {
        *count = (u8)(*count - 1);
        *phase = (u8)sys->unk_126[1]; /* SYS+0x127 reload, never modified */
    }
}
