/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test2/z_en_test2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: the slot
 * test is `objectSlot < 0` (mm's `<= OBJECT_SLOT_NONE` is 3 words off), and mm's animMat block
 * (Actor_SetObjectDependency, Lib_SegmentedToVirtual) is gone: MM3D instead clears self->model and stores the model
 * FUN_004ee478(actor, play, objectSlot, sEnTest2ModelIndices[type], 1) makes. */
#include "game/actors/En_Test2/z_en_test2.h"

extern "C" {

void EnTest2_Update(Actor* thisx, PlayState* play) {
    s32 objectSlot;
    EnTest2* self = (EnTest2*)thisx;

    objectSlot = Object_GetSlot(&play->objectCtx, sEnTest2ObjectIds[ENTEST2_GET_TYPE(&self->actor)]);
    if (objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    if (Object_IsLoaded(&play->objectCtx, objectSlot)) {
        self->model = NULL;
        self->model =
            FUN_004ee478(&self->actor, play, objectSlot, sEnTest2ModelIndices[ENTEST2_GET_TYPE(&self->actor)], 1);
        self->actor.objectSlot = objectSlot;
        self->actor.draw = EnTest2_Draw;

        if (play->lensMode != LENS_MODE_SHOW_ACTORS) {
            self->actor.update = EnTest2_UpdateForLens;
        } else {
            self->actor.update = Actor_Noop;
        }
    }
}
}
