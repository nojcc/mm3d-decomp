/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_F40_Block/z_bg_f40_block.c.
 * FUN_0044d2d4, mm's BgF40Block_Destroy by its slot in the actor's profile (0x65CD40). `this` is `self`. MM3D's: the
 * model is freed too (0x44D2F0). */
#include "game/actors/Bg_F40_Block/z_bg_f40_block.h"

extern "C" {

void FUN_0044d2d4(Actor* thisx, PlayState* play) {
    BgF40Block* self = (BgF40Block*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
