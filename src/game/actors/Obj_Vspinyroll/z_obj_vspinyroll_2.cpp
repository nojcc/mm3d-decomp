/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.c:
 * func_80A3D0FC, which calls func_80A3C6CC out of line where armcc inlines z_obj_vspinyroll.cpp's. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d; func_80A3CBF0, func_80A3CC30 and func_80A3CF10 are static
 * because MM3D inlines them. func_80A3CF4C is 0x3C142C, the second copy of Obj_Spinyroll's func_80A1EA4C
 * (z_obj_spinyroll.cpp). func_80A3D038 (NON_MATCHING) inlines func_80A3C700, func_80A3CBF0, func_80A3D0E8 and
 * func_80A3CF10 (static) and calls func_80A3C6CC out of line; MM3D's func_80A3C700 scales the position step and the
 * 0.05f margin by 2/3 (30 frames a second). */
#include "game/actors/Obj_Vspinyroll/z_obj_vspinyroll.h"

extern "C" {

#ifdef NON_MATCHING
// func_80A3D038: 12 words off, registers only: the game keeps func_80A3C700's result in sl, armcc in r7, shifting the
// registers of func_80A3CF10's two constants.
static s32 func_80A3C700(ObjVspinyroll* self) {
    s32 pad;
    s32 sp30 = self->unk_398 ^ 1;
    Vec3f sp24;

    Math_StepToF(&self->dyna.actor.speed, self->unk_394, self->unk_394 * 0.2f);

    self->dyna.actor.world.pos.x += self->dyna.actor.speed * self->unk_3B4.x * 2.0f / 3.0f;
    self->dyna.actor.world.pos.y += self->dyna.actor.speed * self->unk_3B4.y * 2.0f / 3.0f;
    self->dyna.actor.world.pos.z += self->dyna.actor.speed * self->unk_3B4.z * 2.0f / 3.0f;

    Math_Vec3f_Diff(&self->unk_39C[sp30], &self->dyna.actor.world.pos, &sp24);
    return Math3D_Vec3fMagnitudeSq(&sp24) < (SQ(self->dyna.actor.speed) + 0.05f * 2.0f / 3.0f);
}
#endif

static DynaPolyActor* func_80A3CBF0(ObjVspinyroll* self, PlayState* play) {
    if (self->unk_1A8.unk_1E0 != NULL) {
        return DynaPoly_GetActor(&play->colCtx, self->unk_1A8.unk_1E0->bgId);
    }
    return NULL;
}

static s32 func_80A3CC30(ObjVspinyroll* self, PlayState* play) {
    DynaPolyActor* actor = func_80A3CBF0(self, play);

    if ((actor != NULL) && (Math3D_Vec3fDistSq(&actor->actor.world.pos, &actor->actor.prevPos) > 0.0001f)) {
        return true;
    }
    return false;
}

static void func_80A3CF10(ObjVspinyroll* self) {
    self->actionFunc = func_80A3CF4C;
    self->unk_3C8 = D_80A3D478[OBJVSPINYROLL_GET_1C00(&self->dyna.actor)];
    self->dyna.actor.speed = 0.0f;
}

void func_80A3D0FC(ObjVspinyroll* self, PlayState* play) {
    s32 sp24 = true;

    Math_ScaledStepToS(&self->unk_3C0, 0, self->unk_3C4);
    if (func_80A3CB94(self, play, 0) && func_80A3CC30(self, play)) {
        sp24 = false;
    }

    if (sp24) {
        func_80A3C6CC(self);
        func_80A3CF10(self);
    }
}

#ifdef NON_MATCHING
static void func_80A3D0E8(ObjVspinyroll* self) {
    self->actionFunc = func_80A3D0FC;
}

void func_80A3D038(ObjVspinyroll* self, PlayState* play) {
    s32 sp24 = func_80A3C700(self);

    if (func_80A3CB94(self, play, 1)) {
        self->unk_3C4 = 0x7D0;
        if (func_80A3CBF0(self, play) != NULL) {
            func_80A3D0E8(self);
        } else {
            func_80A3C6CC(self);
            func_80A3CF10(self);
        }
    } else if (sp24 != 0) {
        func_80A3C6CC(self);
        self->unk_3C4 = 120;
        func_80A3CF10(self);
    }
}
#endif
}
