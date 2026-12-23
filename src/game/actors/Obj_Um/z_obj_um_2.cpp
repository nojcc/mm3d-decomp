/* armcc 5.04 b82 matched TU. */
/* FUN_00332028 (0x332028): as mm's func_80B7A0E0: keeps the player on the cart until the time changes, then starts
 * FUN_00248704. Written from the game's code. */
#include "global.h"
#include "game/actors/Obj_Um/z_obj_um.h"

extern "C" {

void FUN_00332028(ObjUm* self, PlayState* play) {
    ObjUm_SetPlayerPosition(self, play);
    self->flags |= 4;
    if (self->lastTime != gCommonData.save.time) {
        ObjUm_ChangeAnim(self, play, 0);
        self->actionFunc = FUN_00248704;
    }
}
}
