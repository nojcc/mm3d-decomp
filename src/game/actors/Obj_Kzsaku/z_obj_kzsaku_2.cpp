/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kzsaku/z_obj_kzsaku.c.
 * FUN_0040a14c, mm's ObjKzsaku_Destroy by its slot in the actor's profile (0x68B4A4). `this` is `self`. MM3D's: the
 * model is freed too (0x40A168). */
#include "game/actors/Obj_Kzsaku/z_obj_kzsaku.h"

extern "C" {

void FUN_0040a14c(Actor* thisx, PlayState* play) {
    ObjKzsaku* self = (ObjKzsaku*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
