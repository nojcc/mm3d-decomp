/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Bombwall/z_bg_ikana_bombwall.c.
 * FUN_004d5b2c, mm's BgIkanaBombwall_Destroy by its slot in the actor's profile (0x65D2E0). `this` is `self`. MM3D's:
 * the model is freed too (0x4D5B54). */
#include "game/actors/Bg_Ikana_Bombwall/z_bg_ikana_bombwall.h"

extern "C" {

void FUN_004d5b2c(Actor* thisx, PlayState* play) {
    BgIkanaBombwall* self = (BgIkanaBombwall*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
