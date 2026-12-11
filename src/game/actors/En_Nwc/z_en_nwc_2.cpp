/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nwc/z_en_nwc.c.
 * EnNwc_Turn in its own unit: EnNwc_ToggleState is defined in z_en_nwc.cpp and this function calls it out of line.
 * MM3D drops the hop and the ground test, and chirps when stateTimer % 17 is 8 (mm's (stateTimer & 0xB) == 8). */
#include "game/actors/En_Nwc/z_en_nwc.h"

extern "C" {

void EnNwc_ToggleState(EnNwc* self); // 0x3DE0E4

void EnNwc_Turn(EnNwc* self, PlayState* play) {
    if (DECR(self->stateTimer) == 0) {
        EnNwc_ToggleState(self);
        return;
    }

    if ((self->stateTimer % 17) == 8) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHICK_SONG);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->fallingRotY, 0xA, 0x1000, 0x800);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
