/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * EnDekunuts_Destroy. The candidate list calls this Play_InitEnvironment. Its own unit so the statics in
 * z_en_dekunuts.cpp stay inlined. `this` is `self`. MM3D also frees the skeleton and the model. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void EnDekunuts_Destroy(Actor* thisx, PlayState* play) {
    EnDekunuts* self = (EnDekunuts*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, NULL);
}
}
