/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Toge/z_obj_toge.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_809A48AC turns
 * the trap by 4000 a frame (mm 0x1770, scaled by 2/3). func_809A4804 is static: MM3D inlines it.
 */
#include "game/actors/Obj_Toge/z_obj_toge.h"

extern "C" {

#ifdef NON_MATCHING
// func_809A48AC, with func_809A4804 inlined: 31 words off. The game makes self + 0x200 in r6 on entry for unk_1B4 and
// unk_1B0 (armcc makes it late, in the wall branch) and keeps play in r7 (armcc r6).
static void func_809A4804(ObjToge* self) {
    self->actionFunc = func_809A481C;
    self->unk_1B0 = 0;
}

void func_809A48AC(ObjToge* self, PlayState* play) {
    s32 pad;
    s32 sp30 = self->unk_194 ^ 1;

    if (self->unk_1B4 && (self->unk_194 == 1)) {
        Math_StepToF(&self->actor.speed, 2.0f, 0.4f);
    } else {
        Math_StepToF(&self->actor.speed, D_809A4CDC[OBJTOGE_GET_700(&self->actor)], 1.5f);
        self->actor.shape.rot.y += 4000;
    }

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, D_809A4D0C[OBJTOGE_GET_4000(&self->actor)] * 30.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_80);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.world.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_198[self->unk_194]);
        self->unk_194 = sp30;
        if (self->unk_1B4 && (self->unk_194 == 0)) {
            func_809A4804(self);
        } else {
            func_809A4744(self);
        }
        Actor_PlaySfx(&self->actor, NA_SE_EV_SPINE_TRAP_MOVE);
    } else {
        s16 yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_198[sp30]) - self->actor.world.rot.y;

        yaw = ABS_ALT(yaw);
        if ((yaw > 0x4000) || (yaw == -0x8000)) {
            self->actor.world.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_198[self->unk_194]);
            self->unk_194 = sp30;
            if (self->unk_1B4 && (self->unk_194 == 0)) {
                func_809A4804(self);
            } else {
                func_809A4744(self);
            }
            Actor_PlaySfx(&self->actor, NA_SE_EV_SPINE_TRAP_MOVE);
        }
    }
}
#endif
}
