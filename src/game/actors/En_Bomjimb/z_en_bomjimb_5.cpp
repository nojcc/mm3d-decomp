/* armcc 5.04 b82 matched TU. */
/* FUN_00508428 (0x508428): starts FUN_004e7a50, seen from further away. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void FUN_00508428(EnBomjimb* self) {
    self->actor.cullingVolumeDistance = 1000.0f;
    self->actor.cullingVolumeScale = 350.0f;
    self->actor.colChkInfo.mass = 0xFF;
    EnBomjimb_ChangeAnim(self, 9, 1.0f);
    self->unk_2CA = 4;
    self->actionFunc = FUN_004e7a50;
}
}
