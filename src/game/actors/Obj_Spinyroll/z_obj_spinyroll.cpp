/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Spinyroll/z_obj_spinyroll.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and FUN_00582b2c's step, 73
 * in MM3D where mm has 0x6E. FUN_00582b2c, FUN_003eb880 and FUN_003c13d8 are mm's func_80A1E9E0, func_80A1EAAC and
 * func_80A1EA4C: the game has a second copy of each for another actor, at other offsets (0x58345C, 0x3EB8BC,
 * 0x3C142C), so the names wait for a caller. */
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

void FUN_003eb880(ObjSpinyroll* self);

void FUN_00582b2c(ObjSpinyroll* self, PlayState* play) {
    self->unk_4DA += 73;
    if (self->unk_4DA > 0xFA0) {
        self->unk_4DA = 0xFA0;
    }
}

#ifdef NON_MATCHING
// 19 words off: FUN_003eb880 is inlined here, where the game calls it; mm's other callers of it are not ported
// yet.
void FUN_003c13d8(ObjSpinyroll* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->unk_4DA, 0, self->unk_4DE)) {
        if (self->unk_4E2 > 0) {
            self->unk_4E2--;
            if (self->unk_4E2 <= 0) {
                FUN_003eb880(self);
            }
        }
    }
}
#endif

void FUN_003eb880(ObjSpinyroll* self) {
    self->actionFunc = func_80A1EAE0;
    self->unk_4DC = D_80A1F20C[self->unk_4A8];
    self->dyna.actor.speed = 0.0f;
}
#ifdef NON_MATCHING
// 17 words off: r5, r6 and r7 hold the direction, the target point and 0.01f in another order.
static void func_80A1DD18(ObjSpinyroll* self) {
    f32 temp_f0;
    Vec3f* sp20 = &self->unk_4AC[self->unk_4A8 ^ 1];

    Math_Vec3f_Diff(sp20, &self->dyna.actor.world.pos, &self->unk_4C4);

    temp_f0 = Math3D_Vec3fMagnitude(&self->unk_4C4);
    if (temp_f0 < 0.01f) {
        Math_Vec3f_Diff(sp20, &self->unk_4AC[self->unk_4A8], &self->unk_4C4);

        temp_f0 = Math3D_Vec3fMagnitude(&self->unk_4C4);
        if (temp_f0 < 0.01f) {
            Math_Vec3f_Copy(&self->unk_4C4, &gZeroVec3f);
            return;
        }
    }
    Math_Vec3f_Scale(&self->unk_4C4, 1.0f / temp_f0);
}

static void func_80A1DE10(ObjSpinyroll* self) {
    self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &self->unk_4AC[self->unk_4A8 ^ 1]);
}

void func_80A1DE84(ObjSpinyroll* self) {
    self->unk_4A8 ^= 1;
    func_80A1DE10(self);
    func_80A1DD18(self);
}
#endif
}
