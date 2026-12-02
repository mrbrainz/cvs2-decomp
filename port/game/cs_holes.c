/* P157: host bodies for CS_PauseMove072 0x2DDE00 and CS_PauseMove082 (src/cs_2DACE0.c), matched there as MWCC
   `static asm` bodies, which the wasm build drops (wasm_fix.py), so the native slice had holes in the pause menu.
   Each is
       jal CS_PauseMove070 / CS_PauseMove080    (delay slot: paddub t5, a0, zero)
       sb zero, 0xC(t5); sb zero, 0xD(t5); sb zero, 0x18(t5)
   t5 still holds the work after the call: CS_PauseMove070/080 and their only callee tr_item_ck (a leaf) never write
   it (build/src/cs_2DACE0.c.o). The PS2 functions take no C parameter but read the caller's $a0
   (CS_PauseMove07/08(arg0)); the parameter here makes live_args.py pass it (it reads the files in GAME_HOLES).
   Weak (#pragma, so live_args.py's definition pattern sees the parameter): a matched C definition wins. */
#include "common.h"
#include "plw.h"

void CS_PauseMove070(CS_PAUSE_WORK *wk);   /* static in the TU, exported in the native copy (wasm_fix.py) */
void CS_PauseMove080(CS_PAUSE_WORK *wk);

#pragma weak CS_PauseMove072
void CS_PauseMove072(CS_PAUSE_WORK *wk) {
    CS_PauseMove070(wk);
    wk->unk_0C = 0;
    wk->unk_0D = 0;
    wk->unk_18 = 0;
}

#pragma weak CS_PauseMove082
void CS_PauseMove082(CS_PAUSE_WORK *wk) {
    CS_PauseMove080(wk);
    wk->unk_0C = 0;
    wk->unk_0D = 0;
    wk->unk_18 = 0;
}
