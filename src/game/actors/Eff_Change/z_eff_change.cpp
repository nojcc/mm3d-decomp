/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Eff_Change/z_eff_change.c: FUN_00451620, mm's EffChange_Update by the update slot
 * of the actor's profile (0x66BBB4). `this` is `self`. */
#include "game/actors/Eff_Change/z_eff_change.h"

extern "C" {

void FUN_00451620(Actor* thisx, PlayState* play) {
    EffChange* self = (EffChange*)thisx;

    self->actionFunc(self, play);
}
}
