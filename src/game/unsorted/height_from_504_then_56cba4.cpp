/* armcc 5.04 b82 matched TU. */
/* FUN_0030b8ec (0x30B8EC): goes to the height at +0x504, clears the speed and sets the function at +0x4EC to 0x56CBA4.
 * Written from the game's code. */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

void FUN_0030b8ec(Actor* thisx) {
    EnFamos* self = (EnFamos*)thisx;

    CopyF32(&thisx->world.pos.y, &self->baseHeight);
    thisx->speed = 0.0f;
    self->actionFunc = FUN_0056cba4;
}
}
