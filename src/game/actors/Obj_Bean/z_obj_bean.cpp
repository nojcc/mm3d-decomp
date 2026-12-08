/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in func_80938780:
 * `csId >= 0` for mm's `csId > CS_ID_NONE`, unk_1B4 54 and (in func_80938AA4) unk_1B2 45 (mm's 36 and 30, scaled
 * for 30 frames a second), and CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's second argument.
 * func_809384E8 is static: MM3D inlines it into func_80938444.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80938958(ObjBean* self, PlayState* play) {
    if (!DynaPolyActor_IsPlayerAbove(&self->dyna)) {
        func_80938804(self);
    }
    func_80936F24(self);
}

static void func_8093876C(ObjBean* self) {
    self->actionFunc = func_80938780;
}

void func_80938728(ObjBean* self, PlayState* play) {
    if (self->unk_200 != 0) {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        func_8093876C(self);
    }
}

static void func_80938408(ObjBean* self) {
    Actor_SetScale(&self->dyna.actor, 0.01f);
    self->actionFunc = func_80938444;
}

void func_809383D0(ObjBean* self, PlayState* play) {
    if (self->unk_1B2 <= 0) {
        self->unk_1FE |= 4;
        func_80938408(self);
    }
}
static void func_80937C30(ObjBean* self) {
    self->unk_1E8 = func_80937CA0;
    self->unk_1EC = FUN_001f7488(12, 40);
    self->unk_1F0 = FUN_001f7488(200, 400);
    self->unk_1F2 = 20;
    self->unk_1F6 = FUN_00376320(100, 800);
    self->unk_1F8 = 20;
}

void func_809385A8(ObjBean* self, PlayState* play) {
    s32 pad;
    s16 sp22;

    self->unk_1AC += 10667;
    self->unk_1AE -= 133;
    sp22 = 6372.0f - (Math_SinS(self->unk_1AC) * self->unk_1AE);
    self->dyna.actor.scale.y = Math_SinS(sp22) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(sp22) * 0.12207746f;
    if (self->unk_1AE < 0) {
        func_80937C30(self);
        func_80937FB0(self);
    }
}

static void func_80937130(ObjBean* self) {
    self->unk_1AC = self->unk_1AE = self->unk_1B0 = 0;
    Actor_SetScale(&self->dyna.actor, 0.0f);
}

static void func_80938AA4(ObjBean* self) {
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.draw = func_80938E00;
    self->unk_1B2 = 45;
    self->actionFunc = func_80938AD8;
}

void func_80938780(ObjBean* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        if (self->dyna.actor.csId >= 0) {
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_1);
        }
        self->unk_1B4 = 54;
        func_80937130(self);
        func_80938AA4(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

void func_80938504(ObjBean* self, PlayState* play);

static void func_809384E8(ObjBean* self) {
    self->unk_1AC = 0x33E9;
    self->actionFunc = func_80938504;
}

void func_80938444(ObjBean* self, PlayState* play) {
    s32 pad;
    s32 sp20 = Math_StepToF(&self->dyna.actor.scale.y, 0.16672663f, 0.01f) & 1;

    sp20 &= Math_StepToF(&self->dyna.actor.scale.x, 0.03569199f, 0.00113f);

    CopyF32(&self->dyna.actor.scale.z, &self->dyna.actor.scale.x);
    if (sp20) {
        if (self->unk_1B2 <= 0) {
            func_809384E8(self);
        }
    } else {
        self->unk_1B2 = 1;
    }
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_PL_PLANT_GROW_UP);
}
}
