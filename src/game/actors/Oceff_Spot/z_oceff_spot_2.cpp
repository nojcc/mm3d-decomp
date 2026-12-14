/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Oceff_Spot/z_oceff_spot.c.
 * OceffSpot_Destroy, in its own unit so the matched functions in z_oceff_spot.cpp stay as they are.
 * `this` is `self`. Both lights are removed, then Magic_Reset. */
#include "game/actors/Oceff_Spot/z_oceff_spot.h"

extern "C" {

void LightContext_RemoveLight(PlayState* play, LightContext* lightCtx, LightNode* light);

void OceffSpot_Destroy(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    OceffSpot* self = (OceffSpot*)thisx;

    LightContext_RemoveLight(play, &play->lightCtx, self->lightNode1);
    LightContext_RemoveLight(play, &play->lightCtx, self->lightNode2);
    Magic_Reset(play);
}
}
