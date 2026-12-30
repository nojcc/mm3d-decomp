/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c
 * func_80ADBD64. `this` is `self`. MM3D's: FUN_00240c08 reads the last frame (0x3B541C); the end of the animation is
 * FUN_0022dc60's test, at a step of 2/3, where mm compares curFrame with it (0x3B5430); the animation table is the one
 * the Business Scrubs share (0x682DB0); each animation change goes through FUN_00315444, inlined (0x3B5460 to
 * 0x3B5474, 0x3B54D4 to 0x3B54E8); the message closes with FUN_001d17fc where mm sets msgMode and stateTimer
 * (0x3B54A0); and FUN_002ec4b4 is where mm sets func_80ADBE80 (0x3B54EC).
 * func_80ADBAB8 (0x3B5504) differs as func_80ADBD64 does (0x3B5534, 0x3B5564, 0x3B5598, 0x3B55CC, 0x3B560C); its wait
 * is 60 for 30 frames a second (0x3B5544, mm: 0x28).
 * func_80ADCD3C (0x2BA6DC): gravity is set before the flags (0x2BA738, 0x2BA744; mm: after); unk_34A and unk_34E
 * (unk_DFE) count at 30 frames a second, mm's 50 as 75 (0x2BA728) and the wait times 3 / 2, rounded (0x2BA764 to
 * 0x2BA788); bit 0x10 of unk_338, which stops the skeleton in EnSellnuts_Update, is cleared before the animation
 * change (0x2BA7AC), which goes through FUN_00315444, inlined (0x2BA7C8 to 0x2BA7DC); and D_80ADD940 is in the play
 * state (0x2BA7F4). */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"
#include "z3Dmessage.h"

extern "C" {

void func_80ADBD64(EnSellnuts* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f) && (self->animIndex == ENSELLNUTS_ANIM_7)) {
        self->animIndex = ENSELLNUTS_ANIM_0;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_0);
    }

    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_338 &= ~2;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->animIndex = ENSELLNUTS_ANIM_8;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_8);
        self->actionFunc = FUN_002ec4b4;
    }
}

void func_80ADBAB8(EnSellnuts* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);

    if (self->unk_368 == 60) {
        self->animIndex = ENSELLNUTS_ANIM_5;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_5);
    }

    self->unk_368++;

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f) && (self->animIndex == ENSELLNUTS_ANIM_5)) {
        self->animIndex = ENSELLNUTS_ANIM_6;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_6);
    }

    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->actionFunc = func_80ADBBEC;
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_19);
    }
}

void func_80ADCD3C(EnSellnuts* self, PlayState* play) {
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_04)) {
        self->unk_338 |= 2;
        self->unk_338 |= 1;
        self->unk_340 = 0x626;
        self->actor.gravity = -1.0f;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.draw = EnSellnuts_Draw;
        self->unk_34A = 75;
        self->unk_DFE = Rand_ZeroOne() * 10.0f * 3.0f / 2.0f + 0.5f;
        self->collider.dim.height = 64;
        self->animIndex = ENSELLNUTS_ANIM_3;
        self->unk_350 = 4;
        Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
        self->unk_338 &= ~0x10;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
        self->actionFunc = func_80ADCC04;
    } else if (play->D_80ADD940 != 0) {
        self->collider.dim.height = 64;
    }
}
}
