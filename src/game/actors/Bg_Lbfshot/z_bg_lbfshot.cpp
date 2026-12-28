/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Lbfshot/z_bg_lbfshot.c: FUN_003f0fbc, mm's BgLbfshot_Destroy by the destroy slot of
 * the actor's profile (0x65DFDC). `this` is `self`. MM3D's also frees the model at +0x210 (0x3F0FE0). */
#include "game/actors/Bg_Lbfshot/z_bg_lbfshot.h"

extern "C" {

void FUN_003f0fbc(Actor* thisx, PlayState* play) {
    BgLbfshot* self = (BgLbfshot*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
