/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * src/game/actors/Bg_Hidan_Firewall/z_bg_hidan_firewall.cpp.
 * FUN_003d56a4 is the second copy of oot3d's BgHidanFirewall_Destroy. Its own unit so the other copy stays as it is.
 * `this` is `self`. */
#include "game/actors/Bg_Hidan_Firewall/z_bg_hidan_firewall.h"

extern "C" {

void FUN_003d56a4(Actor* thisx, PlayState* play) {
    BgHidanFirewall* self = (BgHidanFirewall*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->skelAnimModel, NULL);
}
}
