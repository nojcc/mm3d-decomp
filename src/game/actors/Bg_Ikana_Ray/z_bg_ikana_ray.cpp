/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Ray/z_bg_ikana_ray.c.
 * BgIkanaRay_UpdateCheckForActivation. `this` is `self`. The switch is the low 7 bits of params.
 * While the ray is waiting it updates off screen; activating clears that and sets the action and the draw. */
#include "game/actors/Bg_Ikana_Ray/z_bg_ikana_ray.h"

extern "C" {

void BgIkanaRay_UpdateCheckForActivation(BgIkanaRay* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->actor.params & 0x7F)) {
        self->actionFunc = FUN_002201d0;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.draw = FUN_00495de8;
    }
}
}
