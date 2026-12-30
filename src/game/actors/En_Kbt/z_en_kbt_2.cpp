/* armcc 5.04 b82 matched TU. */
/* EnKbt_ChangeAnim (0x3ED910): plays one of Zubora's animations. Written from the game's code. */
#include "z_en_kbt.h"

static s32 sAnimations[] = { 1, 3, 6, 2, 4, 13, 0, 8, 9, 10, 11, 5, 14, 7 };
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
