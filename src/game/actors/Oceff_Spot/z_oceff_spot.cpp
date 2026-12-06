/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Oceff_Spot/z_oceff_spot.c. Function body unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d; OceffSpot_SetupAction is static here because MM3D inlines it. */
#include "game/actors/Oceff_Spot/z_oceff_spot.h"

extern "C" {

static void OceffSpot_SetupAction(OceffSpot* self, OceffSpotActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void OceffSpot_Wait(OceffSpot* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
    } else {
        OceffSpot_SetupAction(self, OceffSpot_End);
    }
}

// MM3D's frame rate: it grows by 1/30 a frame where mm grows by 0.05, stops at 1, and waits 90 frames, not 60.
void OceffSpot_GrowCylinder(OceffSpot* self, PlayState* play) {
    if (self->unk16C < 1.0f) {
        self->unk16C += 1.0f / 30;
        if (self->unk16C > 1.0f) {
            self->unk16C = 1.0f;
        }
    } else {
        OceffSpot_SetupAction(self, OceffSpot_Wait);
        self->timer = 90;
    }
}
}
