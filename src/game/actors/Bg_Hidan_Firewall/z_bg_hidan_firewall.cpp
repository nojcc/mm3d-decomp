/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * src/game/actors/Bg_Hidan_Firewall/z_bg_hidan_firewall.cpp.
 * FUN_003262d8 is oot3d's BgHidanFirewall_Destroy. Another game copy shares the code shape, so the name is FUN_.
 * MM3D frees the model with FUN_004d196c; oot3d calls FUN_00350f34. `this` is `self`. */
#include "game/actors/Bg_Hidan_Firewall/z_bg_hidan_firewall.h"

extern "C" {

void FUN_003262d8(Actor* thisx, PlayState* play) {
    BgHidanFirewall* self = (BgHidanFirewall*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->skelAnimModel, NULL);
}
}
