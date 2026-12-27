/* armcc 5.04 b82 matched TU. */
/* EnZov_ChangeAnim (0x419384): plays one of Lulu's 16 animations unless it already loops. Written from the game's code.
 */
#include "game/actors/En_Zov/z_en_zov.h"

extern "C" {

void EnZov_ChangeAnim(EnZov* self, s16 animIndex, u8 animMode, f32 morphFrames) {
    u8 animations[] = { 11, 6, 8, 7, 9, 10, 6, 7, 2, 3, 4, 5, 0, 1, 13, 12 };
    if ((self->animIndex != animIndex || animMode != 0) && (u32)animIndex < 16) {
        // mm's function sets startFrame with a switch on the animation; MM3D starts each one at 0.
        f32 startFrame = 0.0f;
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)animations[animIndex], 1.0f, startFrame,
                     FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)animations[animIndex]), animMode,
                     morphFrames);
        self->animIndex = animIndex;
    }
}
}
