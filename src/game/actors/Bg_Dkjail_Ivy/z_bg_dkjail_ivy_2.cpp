/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dkjail_Ivy/z_bg_dkjail_ivy.c.
 * FUN_003b4d68 (mm's BgDkjailIvy_Destroy) in its own unit. MM3D frees the model slot at the collider with
 * FUN_004d196c where mm calls Collider_DestroyCylinder. Named FUN_ because that destroy shape is shared.
 * `this` is `self`. */
#include "game/actors/Bg_Dkjail_Ivy/z_bg_dkjail_ivy.h"

extern "C" {

void FUN_003b4d68(Actor* thisx, PlayState* play) {
    BgDkjailIvy* self = (BgDkjailIvy*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->collider, NULL);
}
}
