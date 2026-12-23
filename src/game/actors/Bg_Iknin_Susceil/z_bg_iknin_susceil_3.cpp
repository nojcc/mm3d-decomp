/* armcc 5.04 b82 matched TU. */
/* FUN_003bed64 (0x3BED64): sets the y velocity to 5 and the function at +0x210 to func_80C0AD64. Written from the
 * game's code. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

extern "C" {

void FUN_003bed64(Actor* thisx) {
    BgIkninSusceil* self = (BgIkninSusceil*)thisx;

    thisx->velocity.y = 5.0f;
    self->actionFunc = func_80C0AD64;
}
}
