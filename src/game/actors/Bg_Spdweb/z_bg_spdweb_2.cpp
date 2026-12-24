/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Spdweb/z_bg_spdweb.c: FUN_003c473c, mm's BgSpdweb_Destroy by the destroy
 * slot of the actor's profile (0x65E1D4), in its own unit so func_809CEEAC stays as it is. `this` is `self`. MM3D's
 * also frees the model. */
#include "game/actors/Bg_Spdweb/z_bg_spdweb.h"

extern "C" {

void FUN_003c473c(Actor* thisx, PlayState* play) {
    BgSpdweb* self = (BgSpdweb*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyTris(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
