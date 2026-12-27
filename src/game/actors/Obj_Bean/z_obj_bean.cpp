/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in func_80938780:
 * `csId >= 0` for mm's `csId > CS_ID_NONE`, unk_1B4 54 and (in func_80938AA4) unk_1B2 45 (mm's 36 and 30, scaled
 * for 30 frames a second), and CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's second argument.
 * func_809384E8 is static: MM3D inlines it into func_80938444.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * func_809381C4: CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's second argument, `csId >= 0` for mm's
 * `csId > CS_ID_NONE`, and unk_1E4 is a u8 (mm's s32). func_80938284 is static: MM3D inlines it.
 * func_809389BC: DynaPolyActor_IsPlayerOnTop is FUN_004ec7dc; func_80938A14 sets the culling flag before clearing
 * draw (mm clears draw first) and sets unk_1B2 to 150 (mm's 100, scaled for 30 frames a second). func_80937238,
 * func_80937268, func_809372A8 and func_80938A14 are static: MM3D inlines them. func_80937238 copies world.pos.y with
 * CopyF32.
 * func_80938834 inlines func_80938874 (static), which in MM3D also sets
 * unk_29A to 30 and unk_29E to 1.
 */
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
static void func_80937C30Inline(ObjBean* self) {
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
        func_80937C30Inline(self);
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

static void func_80938284(ObjBean* self) {
    self->actionFunc = func_80938298;
}

void func_809381C4(ObjBean* self, PlayState* play) {
    self->unk_1E8(self);

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        if (self->dyna.actor.csId >= 0) {
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_1);
        }
        self->unk_1E4 = 2;
        func_80938284(self);
    } else if (self->unk_1E4 == 4) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        Audio_PlaySfx(NA_SE_SY_ERROR);
        self->unk_1E4 = 0;
        func_80937FB0(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

static void func_80937238(ObjBean* self) {
    self->dyna.actor.world.pos.x = self->unk_1BC.x + self->unk_1CC;
    CopyF32(&self->dyna.actor.world.pos.y, &self->unk_1BC.y);
    self->dyna.actor.world.pos.z = self->unk_1BC.z + self->unk_1D0;
}

static void func_80937268(ObjBean* self, PlayState* play) {
    self->unk_1D8 = play->setupPathList[OBJBEAN_GET_PATH_INDEX(&self->dyna.actor)].count - 1;
    self->unk_1DA = 0;
    self->unk_1DC = 1;
}

static void func_809372A8(ObjBean* self) {
    Math_Vec3s_ToVec3f(&self->unk_1BC, self->pathPoints);
}

static void func_80938A14(ObjBean* self) {
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.draw = NULL;
    self->unk_1B2 = 150;
    func_80937130(self);
    self->actionFunc = func_80938A5C;
}

void func_809389BC(ObjBean* self, PlayState* play) {
    if (!FUN_004ec7dc(&self->dyna)) {
        func_80937268(self, play);
        func_809372A8(self);
        func_80937238(self);
        func_80938A14(self);
    }
}

static void func_80938874(ObjBean* self) {
    self->actionFunc = func_809388A8;
    self->dyna.actor.draw = func_80938E00;
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.speed = 0.0f;
    self->unk_29A = 30;
    self->unk_29E = 1;
}

void func_80938834(ObjBean* self, PlayState* play) {
    if (FUN_004ec7dc(&self->dyna)) {
        func_80938874(self);
    }
    func_80936F24(self);
}
}
