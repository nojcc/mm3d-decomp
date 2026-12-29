/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * func_80ADC118 (FUN_002ba83c) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: FUN_00315444 (0x315444) is inlined where mm calls SubS_ChangeAnimationByInfoS. About 26 words off: the
// registers of play and of 0 (0x2BA84C, 0x2BA880). The game's own FUN_00315444 (0x315444), which it inlines here.
static s32 FUN_00315444Inline(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex) {
    s32 ret = SubS_ChangeAnimationByInfoS(skelAnime, animationInfo, animIndex);

    if (animationInfo[animIndex].animation == (struct AnimationHeader*)14) {
        SkelAnime_SetUnk89(skelAnime, true);
    } else {
        SkelAnime_SetUnk89(skelAnime, false);
    }
    return ret;
}

void FUN_002ba83c(EnSellnuts* self, PlayState* play) {
    Vec3f sp34;
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
        Math_SmoothStepToS(&self->unk_364, 0x1C71, 3, 0x100, 0);
        self->unk_344 += self->unk_364;
        self->actor.shape.yOffset = 1500.0f;
        Math_SmoothStepToS(&self->actor.shape.rot.y, 0x4000, 3, 0x7D0, 0);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (DECR(self->unk_34A) == 0) {
        if (!(self->unk_328 % 6)) {
            CopyF32(&sp34.x, &self->actor.world.pos.x);
            CopyF32(&sp34.y, &self->actor.world.pos.y);
            CopyF32(&sp34.z, &self->actor.world.pos.z);
            FUN_0049a2e8(play, 20.0f, &sp34);
        }
        self->actor.velocity.y = 5.0f;
    } else if (!(self->unk_328 % 6)) {
        CopyF32(&sp34.x, &self->actor.world.pos.x);
        CopyF32(&sp34.y, &self->unk_32C);
        CopyF32(&sp34.z, &self->actor.world.pos.z);
        FUN_0049a2e8(play, 20.0f, &sp34);
    }

    if (self->actor.world.pos.y > self->actor.home.pos.y + 22.5f) {
        self->animIndex = ENSELLNUTS_ANIM_9;
        self->unk_360 = 0.3f;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_9);
        Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
        self->actionFunc = FUN_002ecfb0;
    }
}
#endif
}
