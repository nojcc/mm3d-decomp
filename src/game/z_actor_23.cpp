/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_ChangeAnimationByInfo2 has the body of mm's Actor_ChangeAnimationByInfo. MM3D's:
 * the last frame is FUN_00240c0c, which takes the skeleton (0x2F4A6C), and the change is FUN_0046bf8c (0x2F4A98). */
#include "global.h"

extern "C" {

void Actor_ChangeAnimationByInfo2(SkelAnime* skelAnime, AnimationInfo* animationInfo, s32 animIndex) {
    f32 frameCount;

    animationInfo += animIndex;
    if (animationInfo->frameCount > 0.0f) {
        frameCount = animationInfo->frameCount;
    } else {
        frameCount = FUN_00240c0c(skelAnime, animationInfo->animation);
    }

    FUN_0046bf8c(skelAnime, animationInfo->animation, animationInfo->playSpeed, animationInfo->startFrame, frameCount,
                 animationInfo->mode, animationInfo->morphFrames);
}
}
