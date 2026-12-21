/* FUN_0014efcc (0x14EFCC): the destroy the game state built at 0x14C2A0 stores at +0x108 (and the state table at
 * 0x688454 lists). It only calls FUN_0014efd0 (mm's ShrinkWindow_Destroy, z_shrink_window.cpp), the function after it,
 * and armlink's --branchnop made that tail call a NOP. Its own unit, so that armcc does not inline the callee.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0014efd0(void); // 0x14EFD0

void FUN_0014efcc(struct GameState* thisx) {
    FUN_0014efd0();
}
}
