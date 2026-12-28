/* FUN_0031a1f4 (0x31A1F4): whether Gyorg (mm's Boss03) runs the action function at 0x5667F4 with its byte at +0xA18
 * above 1. 0x255CC0 passes the actor at play+0xD1D4, mm's sGyorg, and 0x46282C calls it too. Written from the game's
 * code: no zeldaret counterpart. */
#include "game/actors/Boss_03/z_boss_03.h"

extern "C" bool FUN_0031a1f4(Boss03* self) {
    if ((self->actionFunc == FUN_005667f4) && (self->unk_A18 > 1)) {
        return true;
    }
    return false;
}
