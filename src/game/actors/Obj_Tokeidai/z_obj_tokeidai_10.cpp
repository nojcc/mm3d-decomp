/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_ExteriorGear_Draw. `this` is `self`. MM3D's: it works on a copy of the actor's matrix (0x4ECB9C) and
 * draws the first model with it (0x4ECC7C to 0x4ECC98); FUN_0021e974 turns it around x (0x4ECC28). */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: the order of two arguments in two calls of FUN_0021f63c (0x4ECBD0, 0x4ECC50).
void ObjTokeidai_ExteriorGear_Draw(Actor* thisx, PlayState* play) {
    ObjTokeidai* self = (ObjTokeidai*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0021f63c(&mtx, MTXMODE_APPLY, 0.0f, self->yTranslation, 0.0f);
    FUN_0021f63c(&mtx, MTXMODE_APPLY, 0.0f, 0.0f, -1791.0f);
    Mtx_RotateYS(&mtx, -self->actor.shape.rot.y, MTXMODE_APPLY);
    FUN_0021e974(&mtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)-self->xRotation));
    Mtx_RotateYS(&mtx, thisx->shape.rot.y, MTXMODE_APPLY);
    FUN_0021f63c(&mtx, MTXMODE_APPLY, 0.0f, 0.0f, 1791.0f);
    FUN_0022ae28(&mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->minuteRingOrExteriorGearRotation));

    if (self->models[0] != NULL) {
        FUN_001fe898(self->models[0], &mtx);
        FUN_0020a898(self->models[0], 0);
    }
}
#endif
}
