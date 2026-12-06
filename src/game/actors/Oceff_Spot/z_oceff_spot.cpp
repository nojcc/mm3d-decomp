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
}
