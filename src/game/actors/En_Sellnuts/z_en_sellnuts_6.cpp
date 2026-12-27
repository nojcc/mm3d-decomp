/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * func_80ADB254. `this` is `self`. MM3D's: the end of the animation is FUN_0022dc60's test, at a step of 2/3, where mm
 * compares curFrame with the last frame (0x2BAAE4); each animation change goes through FUN_00315444, inlined (0x2BAAD0
 * to 0x2BAC98); the wait in animation 17 is mm's times 3/2, rounded (0x2BAC38 to 0x2BAC5C); the wait
 * in animation 16 comes from FUN_001f7488, a Rand_S16Offset at 3/2 (0x2BAB54); and the animation table is the one the
 * Business Scrubs share (0x682DB0). */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

// The game's own FUN_00315444 (0x315444), which it inlines here.
static s32 FUN_00315444Inline(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex) {
    s32 ret = SubS_ChangeAnimationByInfoS(skelAnime, animationInfo, animIndex);

    if (animationInfo[animIndex].animation == (struct AnimationHeader*)14) {
        SkelAnime_SetUnk89(skelAnime, true);
    } else {
        SkelAnime_SetUnk89(skelAnime, false);
    }
    return ret;
}

void func_80ADB254(EnSellnuts* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
    if (((self->actor.playerHeightRel < 50.0f) && (self->actor.playerHeightRel > -50.0f) ? true : false) &&
        ((self->actor.xzDistToPlayer < 200.0f) ? true : false)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
        self->actionFunc = FUN_002ec758;
        self->animIndex = ENSELLNUTS_ANIM_3;
        self->collider.dim.height = 64;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_3);
    } else if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
        if ((self->animIndex == ENSELLNUTS_ANIM_4) || (self->animIndex == ENSELLNUTS_ANIM_18)) {
            self->animIndex = ENSELLNUTS_ANIM_17;
            self->collider.dim.height = 0;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
            FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_17);
        } else if (self->animIndex == ENSELLNUTS_ANIM_2) {
            self->animIndex = ENSELLNUTS_ANIM_16;
            self->collider.dim.height = 32;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
            FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_16);
        } else if (self->animIndex == ENSELLNUTS_ANIM_17) {
            if (DECR(self->unk_DFE) == 0) {
                self->unk_DFE = Rand_ZeroOne() * 10.0f * 3.0f / 2.0f + 0.5f;
                self->animIndex = ENSELLNUTS_ANIM_2;
                self->collider.dim.height = 32;
                FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_2);
            }
        } else if (self->animIndex == ENSELLNUTS_ANIM_16) {
            if (DECR(self->unk_DFE) == 0) {
                self->unk_DFE = FUN_001f7488(40, 40);
                self->animIndex = ENSELLNUTS_ANIM_18;
                self->collider.dim.height = 32;
                FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_18);
            }
        }
    }
}
}
