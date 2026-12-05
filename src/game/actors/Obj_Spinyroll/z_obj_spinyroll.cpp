/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Spinyroll/z_obj_spinyroll.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Spinyroll/z_obj_spinyroll.h"

extern "C" {

s32 func_80A1E334(CollisionContext* colCtx, f32* arg1, CollisionPoly** polyOut, s32* bgId, Vec3f* arg4,
                  ObjSpinyroll* self) {
    f32 temp_f0 = BgCheck_EntityRaycastFloor5(colCtx, polyOut, bgId, &self->dyna.actor, arg4);

    *arg1 = temp_f0;
    return *arg1 > (BGCHECK_Y_MIN + 1);
}

s32 func_80A1E394(CollisionContext* colCtx, f32* arg1, CollisionPoly** polyOut, s32* bgId, Vec3f* arg4,
                  ObjSpinyroll* self) {
    return BgCheck_EntityCheckCeiling(colCtx, arg1, arg4, 24.0f, polyOut, bgId, &self->dyna.actor);
}
}
