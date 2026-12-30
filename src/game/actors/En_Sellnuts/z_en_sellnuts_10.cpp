/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c
 * func_80ADBD64. `this` is `self`. MM3D's: FUN_00240c08 reads the last frame (0x3B541C); the end of the animation is
 * FUN_0022dc60's test, at a step of 2/3, where mm compares curFrame with it (0x3B5430); the animation table is the one
 * the Business Scrubs share (0x682DB0); each animation change goes through FUN_00315444, inlined (0x3B5460 to
 * 0x3B5474, 0x3B54D4 to 0x3B54E8); the message closes with FUN_001d17fc where mm sets msgMode and stateTimer
 * (0x3B54A0); and FUN_002ec4b4 is where mm sets func_80ADBE80 (0x3B54EC). */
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
}
