/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Yasi/z_obj_yasi.c: FUN_003b4d68, mm's ObjYasi_Destroy by the destroy slot
 * of the actor's profile (0x68D160). `this` is `self`. MM3D's also frees the model. */
#include "game/actors/Obj_Yasi/z_obj_yasi.h"

extern "C" {

void FUN_003b4d68(Actor* thisx, PlayState* play) {
    ObjYasi* self = (ObjYasi*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
