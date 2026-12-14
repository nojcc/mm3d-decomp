/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c.
 * EnJso2_WaitAfterSlash, in its own unit so EnJso2_SetupWaitAfterSlash stays inlined into the matched slash.
 * `this` is `self`. The attack timer is Rand_S16Offset through the frame-scaled FUN_001f7488.
 * The hard flag is set before the slash flag is cleared; mm clears the slash flag first. */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

void EnJso2_WaitAfterSlash(EnJso2* self, PlayState* play) {
    if (self->timer == 0) {
        self->attackTimer = FUN_001f7488(30, 30);
        self->bodyCollider.base.acFlags |= AC_HARD;
        self->slashHitSomething = false;
        EnJso2_SetupCirclePlayer(self, play);
    }
}
}
