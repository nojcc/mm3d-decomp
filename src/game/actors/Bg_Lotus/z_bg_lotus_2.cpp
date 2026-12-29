/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Lotus/z_bg_lotus.c.
 * FUN_00389d40, mm's BgLotus_Destroy by its slot in the actor's profile (0x65E014). `this` is `self`. MM3D's: the model
 * is freed too (0x389D5C). */
#include "game/actors/Bg_Lotus/z_bg_lotus.h"

extern "C" {

void FUN_00389d40(Actor* thisx, PlayState* play) {
    BgLotus* self = (BgLotus*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
