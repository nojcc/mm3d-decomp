/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * func_80ADC118 (FUN_002ba83c) is NON_MATCHING: see the comment on it. `this` is `self`.
 * func_80ADC034, which it sets. MM3D's: unk_364 is added at 2/3 (0x2ECFC0 to 0x2ECFF4) and unk_360 grows by 2/3 of mm's
 * 0.1 (0x2ED024), the speed is set before unk_360 in the first arm too (0x2ED014), and the height is compared with the
 * start's and not the other way round (0x2ED040), and the animation change goes through FUN_00315444, inlined, with the
 * table the Business Scrubs share (0x682DB0; 0x2ED05C to 0x2ED088). The file uses CopyF32. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

void func_80ADC034(EnSellnuts* self, PlayState* play) {
    self->unk_344 += STEP_30FPS(self->unk_364);
    if (self->unk_360 >= 1.0f) {
        self->actor.velocity.y = 5.0f;
        self->unk_360 = 1.0f;
    } else {
        self->actor.velocity.y = 5.0f;
        self->unk_360 += 0.1f * 2.0f / 3.0f;
    }

    if (self->actor.world.pos.y > self->actor.home.pos.y + 200.0f) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.2f, 1.0f);
        self->animIndex = ENSELLNUTS_ANIM_10;
        FUN_00315444Inline(&self->skelAnime, sEnAkindonutsAnimationInfo, ENSELLNUTS_ANIM_10);
        self->unk_368 = 0;
        self->actionFunc = func_80ADC37C;
    }
}

#ifdef NON_MATCHING
// Not matched: play and the 0 are in each other's registers (0x2BA84C, 0x2BA880), and the game forms self + 0xC00
// before DECR's test (0x2BA8E8). MM3D's: FUN_0022dc60 tests the end of the animation at a step of 2/3 (0x2BA874), the
// dust comes every 6 frames (0x2BA90C; mm's 4) from FUN_0049a2e8, the height is compared with the start's (0x2BA9A0),
// and the animation change is FUN_00315444, inlined (0x2BA9CC).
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
        self->actionFunc = func_80ADC034;
    }
}
#endif
}
