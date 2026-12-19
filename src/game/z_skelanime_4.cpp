/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_skelanime.c.
 * FUN_0050f550 and FUN_00512ba4 are Animation_PlayOnce and Animation_PlayLoop by index: MM3D passes the animation's
 * index in the skeleton's list as the animation, and FUN_00240c0c (Animation_GetLastFrame) takes the skeleton too.
 * FUN_00512ba4's callers pass the index as an int. Their own unit, so Animation_Change inlines into them only. */
#include "global.h"

extern "C" {

static void Animation_Change(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed, f32 startFrame,
                             f32 endFrame, u8 mode, f32 morphFrames) {
    Animation_ChangeImpl(skelAnime, animation, playSpeed, startFrame, endFrame, mode, morphFrames, ANIMTAPER_NONE);
}

void FUN_0050f550(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    Animation_Change(skelAnime, animation, 1.0f, 0.0f, FUN_00240c0c(skelAnime, animation), ANIMMODE_ONCE, 0.0f);
}

void FUN_00512ba4(SkelAnime* skelAnime, s32 animIndex) {
    Animation_Change(skelAnime, (struct AnimationHeader*)animIndex, 1.0f, 0.0f,
                     FUN_00240c0c(skelAnime, (struct AnimationHeader*)animIndex), ANIMMODE_LOOP, 0.0f);
}
}
