/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_Monkey_ChangeAnim, in its own unit: in z_en_mnk.cpp armcc would inline it into EnMnk_Monkey_SetAnim, where the
 * game calls it. MM3D's differences: the animations are indices (sMonkeyAnimations, a byte each), Animation_Change and
 * Animation_GetLastFrame are FUN_0046bf8c and FUN_00240c08, and the reversed animations (4 and 6) play from frame 0
 * to their last frame at speed -1, where mm plays them from the last frame to 0. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

void EnMnk_Monkey_ChangeAnim(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames) {
    s32 pad;

    if (animIndex == 100) {
        animIndex = (s32)Rand_ZeroFloat(3.99f) + 7;
    }
    if ((animIndex == 4) || (animIndex == 6)) {
        FUN_0046bf8c(&self->skelAnime, (AnimationHeader*)sMonkeyAnimations[animIndex], -1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (AnimationHeader*)sMonkeyAnimations[animIndex]), animMode,
                     morphFrames);
    } else {
        FUN_0046bf8c(&self->skelAnime, (AnimationHeader*)sMonkeyAnimations[animIndex], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (AnimationHeader*)sMonkeyAnimations[animIndex]), animMode,
                     morphFrames);
    }
    self->unk_3E0 = 0;
    self->animIndex = animIndex;
}
}
