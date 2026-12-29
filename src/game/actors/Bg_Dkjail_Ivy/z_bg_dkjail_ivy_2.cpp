/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dkjail_Ivy/z_bg_dkjail_ivy.c.
 * FUN_004731a0, mm's BgDkjailIvy_Destroy by its slot in the actor's profile (0x65CAFC). `this` is `self`. MM3D's: the
 * model is freed too (0x4731C8). */
#include "game/actors/Bg_Dkjail_Ivy/z_bg_dkjail_ivy.h"

extern "C" {

void FUN_004731a0(Actor* thisx, PlayState* play) {
    BgDkjailIvy* self = (BgDkjailIvy*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
