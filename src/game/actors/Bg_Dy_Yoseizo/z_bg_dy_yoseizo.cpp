/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dy_Yoseizo/z_bg_dy_yoseizo.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * BgDyYoseizo_Bob, func_80A0AFDC and BgDyYoseizo_UpdateEyes are static because MM3D inlines them into
 * func_80A0B5F0. BgDyYoseizo_Bob scales gameplayFrames by 2/3 before the 1000 (20 fps to 30 fps). func_80A0B5F0
 * plays the upgrade animation at 1.5 where mm's plays it at 1. func_80A0AFDC loops its animation from frame 0 at
 * speed 1 where mm's plays it once from 0 to 46, and clears unk2F8 after unk2F4 where mm's clears it first.
 * BgDyYoseizo_UpdateEyes tests eyeIndex > 2 where mm's tests >= 3, and blinks after 1.5 times mm's wait, rounded.
 * Animations are indices into sBgDyYoseizoAnimations, and Animation_GetLastFrame is FUN_00240c08, which takes the
 * skeleton too.
 * func_80A0B078 and func_80A0B184 inline BgDyYoseizo_Bob and func_80A0AFDC too.
 */
#include "game/actors/Bg_Dy_Yoseizo/z_bg_dy_yoseizo.h"

extern "C" {

static void BgDyYoseizo_UpdateEyes(BgDyYoseizo* self) {
    if (self->blinkTimer != 0) {
        self->blinkTimer--;
    }

    if (self->blinkTimer == 0) {
        self->eyeIndex++;
        if (self->eyeIndex > 2) {
            self->eyeIndex = 0;
            self->blinkTimer = ((s32)Rand_ZeroFloat(60.0f) + 20) * 3.0f * 0.5f + 0.5f;
        }
    }
}

static void BgDyYoseizo_Bob(BgDyYoseizo* self, PlayState* play) {
    self->actor.shape.yOffset = Math_SinS(play->gameplayFrames * 2.0f / 3.0f * 1000) * 15.0f;
}

static void func_80A0AFDC(BgDyYoseizo* self) {
    FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_SPIN_LAY_DOWN], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_SPIN_LAY_DOWN]), ANIMMODE_LOOP,
                 0.0f);
    self->actionFunc = func_80A0AE1C;
    Actor_PlaySfx(&self->actor, NA_SE_VO_FR_LAUGH_0);
    Actor_PlaySfx(&self->actor, NA_SE_EV_GREAT_FAIRY_VANISH);
    self->actor.velocity.y = 0.0f;
    self->unk2F0 = 0.0f;
    self->unk2F4 = 0.0f;
    self->unk2F8 = 0;
    self->actor.shape.yOffset = 0.0f;
}

void func_80A0B5F0(BgDyYoseizo* self, PlayState* play) {
    BgDyYoseizo_Bob(self, play);

    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN]), ANIMMODE_LOOP,
                     0.0f);
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 5)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_START_GIVING_UPGRADE], 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_START_GIVING_UPGRADE]),
                     ANIMMODE_ONCE, -5.0f);
        Actor_PlaySfx(&self->actor, NA_SE_VO_FR_SMILE_0);
        self->mouthIndex = 1;
        self->eyeIndex = 0;
        self->actionFunc = func_80A0B500;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 6)) {
        func_80A0AFDC(self);
    }

    BgDyYoseizo_UpdateEyes(self);
}

void func_80A0B078(BgDyYoseizo* self, PlayState* play) {
    BgDyYoseizo_Bob(self, play);
    SkelAnime_Update(&self->skelAnime);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 7)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN]), ANIMMODE_LOOP,
                     0.0f);
        self->actionFunc = func_80A0B184;
    } else if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
               (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 6)) {
        func_80A0AFDC(self);
    }
}

void func_80A0B184(BgDyYoseizo* self, PlayState* play) {
    BgDyYoseizo_Bob(self, play);
    SkelAnime_Update(&self->skelAnime);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 8)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_SHOWING_ITEM], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_SHOWING_ITEM]),
                     ANIMMODE_LOOP, 0.0f);
        self->actionFunc = func_80A0B078;
    } else if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
               (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 6)) {
        func_80A0AFDC(self);
    }
}
}
