/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Dharma/z_bg_ikana_dharma.c.
 * BgIkanaDharma_Destroy, in its own unit so the matched functions in z_bg_ikana_dharma.cpp stay as they are.
 * `this` is `self`. The first hit lives in PlayState. MM3D frees the model with func_0048E654. */
#include "game/actors/Bg_Ikana_Dharma/z_bg_ikana_dharma.h"

extern "C" {

void BgIkanaDharma_Destroy(Actor* thisx, PlayState* play) {
    BgIkanaDharma* self = (BgIkanaDharma*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
    if (play->sFirstHitBgIkanaDharma == &self->dyna.actor) {
        play->sFirstHitBgIkanaDharma = NULL;
    }
}
}
