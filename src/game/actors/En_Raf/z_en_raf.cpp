/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Raf/z_en_raf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - the skeleton is an Unk63A514 (include/grezzo/class_0063a3b8.h): sAnimations holds animation indices,
 *   Animation_GetLastFrame is FUN_0060a69c and Animation_Change is FUN_005a9350;
 * - EnRaf_ChangeAnim's morph frames are -2.0f (mm's -4.0f). */
#include "game/actors/En_Raf/z_en_raf.h"

typedef enum CarnivorousLilyPadAnimation {
    /* 0 */ CARNIVOROUS_LILY_ANIM_IDLE,
    /* 1 */ CARNIVOROUS_LILY_ANIM_CLOSE,
    /* 2 */ CARNIVOROUS_LILY_ANIM_CHEW,
    /* 3 */ CARNIVOROUS_LILY_ANIM_SPIT,
    /* 4 */ CARNIVOROUS_LILY_ANIM_CONVULSE,
    /* 5 */ CARNIVOROUS_LILY_ANIM_DEATH,
    /* 6 */ CARNIVOROUS_LILY_ANIM_MAX
} CarnivorousLilyPadAnimation;

extern const s32 D_00681F58[CARNIVOROUS_LILY_ANIM_MAX]; // 0x681F58: sAnimations, {2, 4, 3, 2, 0, 1}
extern const u8 D_00681EF8[CARNIVOROUS_LILY_ANIM_MAX];  // 0x681EF8: sAnimationModes

extern "C" {

void EnRaf_ChangeAnim(EnRaf* self, s32 animIndex) {
    f32 startFrame = 0.0f;
    f32 playSpeed = 1.0f;

    self->animEndFrame = FUN_0060a69c(&self->skelAnime, D_00681F58[animIndex]);
    if (animIndex == CARNIVOROUS_LILY_ANIM_IDLE) {
        startFrame = self->animEndFrame;
    } else if (animIndex == CARNIVOROUS_LILY_ANIM_CLOSE) {
        playSpeed = 2.0f;
    }
    FUN_005a9350(&self->skelAnime, D_00681F58[animIndex], D_00681EF8[animIndex], startFrame, self->animEndFrame, 0.0f,
                 playSpeed, -2.0f);
}
}
