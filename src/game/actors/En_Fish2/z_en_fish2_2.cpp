/* armcc 5.04 b82. EnFish2_ChangeAnim is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish2/z_en_fish2.c:
 * EnFish2_ChangeAnim. Its own file, so z_en_fish2.cpp's func_80B28B5C keeps calling it out of line.
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. The last frame comes from
 * FUN_00240c08 and the change from FUN_0046bf8c, and the animations are indices (sEnFish2Animations,
 * mm's sAnimations; sEnFish2AnimationModes, mm's sAnimationModes). The morph is -2.0f (mm: -10.0f).
 * When the looked-up animation index is 4 the play speed is 1.5f and skelAnime.unk_89 is set (mm: 1.0f, and no byte).
 */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

extern s32 sEnFish2Animations[];
extern u8 sEnFish2AnimationModes[];

#ifdef NON_MATCHING
// The game recomputes the skelAnime base after FUN_0046bf8c and stores skelAnime.unk_89 at that base + 0x89.
// armcc stores it at self + 0x281.
void EnFish2_ChangeAnim(EnFish2* self, s32 animIndex) {
    f32 startFrame;

    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnFish2Animations[animIndex]);

    startFrame = 0.0f;
    if (self->animIndex == FISH2_ANIM_3) {
        startFrame =
            FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnFish2Animations[self->animIndex]) - 21.0f;
    }

    if (self->animIndex == FISH2_ANIM_2) {
        self->animEndFrame =
            FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnFish2Animations[self->animIndex]) - 21.0f;
    }

    if (sEnFish2Animations[self->animIndex] == 4) {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnFish2Animations[self->animIndex], 1.5f, startFrame,
                     self->animEndFrame, sEnFish2AnimationModes[self->animIndex], -2.0f);
        self->skelAnime.unk_89 = 1;
    } else {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnFish2Animations[self->animIndex], 1.0f, startFrame,
                     self->animEndFrame, sEnFish2AnimationModes[self->animIndex], -2.0f);
        self->skelAnime.unk_89 = 0;
    }
}
#endif
}
