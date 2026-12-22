/* armcc 5.04 b82 matched TU. */
/* EnKbt_ChangeAnim (0x3ED910): plays one of Zubora's animations. Written from the game's code. */
#include "z_en_kbt.h"

static struct AnimationHeader* sAnimations[] = {
    (struct AnimationHeader*)1,  (struct AnimationHeader*)3,  (struct AnimationHeader*)6,  (struct AnimationHeader*)2,
    (struct AnimationHeader*)4,  (struct AnimationHeader*)13, (struct AnimationHeader*)0,  (struct AnimationHeader*)8,
    (struct AnimationHeader*)9,  (struct AnimationHeader*)10, (struct AnimationHeader*)11, (struct AnimationHeader*)5,
    (struct AnimationHeader*)14, (struct AnimationHeader*)7
};
static f32 sMorphFrames[] = { -5.0f, -5.0f, -5.0f, -5.0f, -5.0f, -5.0f, -5.0f,
                              -5.0f, -5.0f, -5.0f, -5.0f, -5.0f, 0.0f,  0.0f };

extern "C" {

void EnKbt_ChangeAnim(EnKbt* self, s32 animIndex) {
    u8 animModes[] = { 0, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0 };
    if (animIndex != self->animIndex) {
        FUN_0046bf8c(&self->skelAnime, sAnimations[animIndex], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimations[animIndex]), animModes[animIndex],
                     sMorphFrames[animIndex]);
        self->animIndex = animIndex;
    }
}
}
