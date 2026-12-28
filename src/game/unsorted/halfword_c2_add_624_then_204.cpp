/* armcc 5.04 b82 matched TU. */
/* FUN_00489b5c (0x489B5C): adds 624 to the halfword at +0xC2, then runs the function at +0x204. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Oceff_Storm/z_oceff_storm.h"

extern "C" {

void FUN_00489b5c(OceffStorm* self, PlayState* play) {
    self->actor.shape.rot.y += 624;
    self->actionFunc(self, play);
}
}
