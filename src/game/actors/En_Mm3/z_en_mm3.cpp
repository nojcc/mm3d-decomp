/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm3/z_en_mm3.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80A6F2C8 inlines
 * func_80A6F22C, static here, and func_80A6F9C8, which MM3D also has out of line for func_80A6FEEC
 * (z_en_mm3_2.cpp). EnMm3_Update's skeleton update is FUN_004cfab0 and its oc set is FUN_002130a4.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

static s32 func_80A6F22C(EnMm3* self) {
    s16 abs = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y);

    abs = ABS_ALT(abs);
    if (abs < 0x4000) {
        return true;
    }
    return false;
}

void func_80A6F9C8(EnMm3* self) {
    self->actionFunc = func_80A6F9DC;
}

void func_80A6F2C8(EnMm3* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x278A, &self->actor);
        self->unk_2B4 = 0x278A;
        func_80A6F9C8(self);
    } else if (func_80A6F22C(self)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }

    Math_SmoothStepToS(&self->headRot.x, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->headRot.y, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->torsoRot.x, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 5, 0x1000, 0x100);
}

#ifdef NON_MATCHING
// 12 words off, the game's length: focus.pos goes to Actor_TrackPlayer as the game passes it (Vec3fArg, a copy
// on the stack through core registers, by address); left: register choice around the call (the game loads
// x into r0 and z into r1, armcc both into r1) and the prologue's mov order.
void EnMm3_Update(Actor* thisx, PlayState* play) {
    EnMm3* self = (EnMm3*)thisx;

    self->actionFunc(self, play);
    FUN_004cfab0(&self->skelAnime);
    if (self->unk_2B0 & 1) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    }
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

#ifdef NON_MATCHING
// EnMm3_Init, with func_80A6F270 inlined: 12 words off, all register numbering in the stores after
// Actor_UpdateBgCheckInfo (the game: zero in r1, 1 in r2, the 0xAFE offset in r3 and the 0xB00 base in r0; here r2,
// r3, ip and r1). world.pos.y is copied through a core register right after Actor_UpdateBgCheckInfo (mm: last,
// before func_80A6F270); there, plain assignment is 14 off and CopyF32 at mm's place 35.
static void func_80A6F270(EnMm3* self) {
    self->unk_1DC = 1;
    self->unk_2B0 &= ~1;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnMm3AnimationInfo, ENMM3_ANIM_5);
    self->actionFunc = func_80A6F2C8;
}

void EnMm3_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnMm3* self = (EnMm3*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 21.0f);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, OBJECT_MM_ANIM_00A4E0, (s32)self->jointTable,
                 (s32)self->morphTable, OBJECT_MM_LIMB_MAX);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)OBJECT_MM_ANIM_00A4E0, -1.0f,
                 FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)OBJECT_MM_ANIM_00A4E0), 0.0f, ANIMMODE_ONCE,
                 0.0f);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, -1, 0, -1);
    self->actor.unk_020[0] |= 8;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnMm3CylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, NULL, &sEnMm3ColChkInfoInit);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
    self->actor.parent = NULL;
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    self->unk_1DC = 1;
    self->unk_2B4 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 &= ~1;
    func_80A6F270(self);
}
#endif
}
