/* armcc 5.04 b82 matched TU. */
/* FUN_00443f30 (0x443F30): starts the stand up animation and sets the function func_808D0C58. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

void FUN_00443f30(EnFloormas* self) {
    FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_STAND_UP, -3.0f);
    self->actionFunc = func_808D0C58;
}
}
