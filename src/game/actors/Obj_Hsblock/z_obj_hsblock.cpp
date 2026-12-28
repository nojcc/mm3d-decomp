/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hsblock/z_obj_hsblock.c. Function body unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d. sFocusHeights, the first of the file's statics, is placed at its address (symbols/data.csv).
 * FUN_0043872c (mm's ObjHsblock_Destroy) also frees MM3D's model (0x438748). */
#include "game/actors/Obj_Hsblock/z_obj_hsblock.h"

extern "C" {

static f32 sFocusHeights[] = { 85.0f, 85.0f, 0.0f };

void ObjHsblock_Update(Actor* thisx, PlayState* play) {
    ObjHsblock* self = (ObjHsblock*)thisx;

    if (self->actionFunc != NULL) {
        self->actionFunc(self, play);
    }
    Actor_SetFocus(&self->dyna.actor, sFocusHeights[OBJHSBLOCK_GET_3(thisx)]);
}

void FUN_0043872c(Actor* thisx, PlayState* play) {
    ObjHsblock* self = (ObjHsblock*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
