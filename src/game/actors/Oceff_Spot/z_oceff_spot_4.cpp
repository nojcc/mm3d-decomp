/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Oceff_Spot/z_oceff_spot.c.
 * OceffSpot_End. `this` is `self`. MM3D's: the light fades by 1/30 a frame (0x25F5E8) and stops at 0 (0x25F5F4). */
#include "game/actors/Oceff_Spot/z_oceff_spot.h"

extern "C" {

void OceffSpot_End(OceffSpot* self, PlayState* play) {
    if (self->unk16C > 0.0f) {
        self->unk16C -= 1.0f / 30;
        if (self->unk16C < 0.0f) {
            self->unk16C = 0.0f;
        }
    } else {
        Actor_Kill(&self->actor);
        if ((R_TIME_SPEED != 400) && !play->msgCtx.blockSunsSong) {
            if ((play->msgCtx.ocarinaAction != OCARINA_ACTION_CHECK_NOTIME_DONE) ||
                (play->msgCtx.ocarinaMode != OCARINA_MODE_PLAYED_SUNS)) {
                gCommonData.sunsSongState = SUNSSONG_START;
            }
        } else {
            play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        }
    }
}
}
