/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_skelanime.c.
 * Function bodies unchanged. */
#include "global.h"

extern "C" {

void FUN_0046bf8c(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed, f32 startFrame, f32 endFrame,
                  u8 mode, f32 morphFrames) {
    Animation_ChangeImpl(skelAnime, animation, playSpeed, startFrame, endFrame, mode, morphFrames, ANIMTAPER_NONE);
}

void Animation_MorphToLoop(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 morphFrames) {
    FUN_0046bf8c(skelAnime, animation, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, morphFrames);
}

s32 SkelAnime_Update(SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(NULL);
}
}
