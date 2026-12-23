/* armcc 5.04 b82 matched TU. */
/* FUN_00313b64 (0x313B64): sets the speed to 2 / 3 and the function at +0x254 to func_809A48AC. Written from the game's
 * code. */
#include "game/actors/Obj_Toge/z_obj_toge.h"

extern "C" {

void FUN_00313b64(ObjToge* self) {
    self->actor.speed = 2.0f / 3;
    self->actionFunc = func_809A48AC;
}
}
