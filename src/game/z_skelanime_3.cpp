/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_skelanime.c.
 * FUN_005153c0 is Animation_MorphToLoop by handle. Its own unit, so Animation_MorphToLoop in z_skelanime.cpp
 * stays as it is. The animation pointer is loaded through the handle. Animation_Change is defined after its
 * caller: that is the direction the two zero arguments are copied, as on Animation_PlayLoopSetSpeed. */
#include "global.h"

extern "C" {

static void Animation_Change(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed, f32 startFrame,
                             f32 endFrame, u8 mode, f32 morphFrames);

void FUN_005153c0(SkelAnime* skelAnime, struct AnimationHeader** animation, f32 morphFrames) {
    Animation_Change(skelAnime, *animation, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, morphFrames);
}

static void Animation_Change(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed, f32 startFrame,
                             f32 endFrame, u8 mode, f32 morphFrames) {
    Animation_ChangeImpl(skelAnime, animation, playSpeed, startFrame, endFrame, mode, morphFrames, ANIMTAPER_NONE);
}
}
