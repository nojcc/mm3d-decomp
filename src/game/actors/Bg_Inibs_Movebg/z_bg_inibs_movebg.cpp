/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Inibs_Movebg/z_bg_inibs_movebg.c.
 * FUN_004b3d18 is mm's BgInibsMovebg_Destroy; `this` is `self`. MM3D also frees the model at +0x20C
 * (func_0048E654, 0x4B3D3C). */
#include "game/actors/Bg_Inibs_Movebg/z_bg_inibs_movebg.h"

extern "C" {

void FUN_004b3d18(Actor* thisx, PlayState* play) {
    BgInibsMovebg* self = (BgInibsMovebg*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
