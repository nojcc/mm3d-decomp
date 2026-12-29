/* armcc 5.04 b82. FUN_0051719c is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_skelanime.c.
 * FUN_0050f550 and FUN_00512ba4 are Animation_PlayOnce and Animation_PlayLoop by index: MM3D passes the animation's
 * index in the skeleton's list as the animation, and FUN_00240c0c (Animation_GetLastFrame) takes the skeleton too.
 * FUN_00512ba4's callers pass the index as an int. Animation_PlayLoop and Animation_PlayLoopSetSpeed take the address
 * of the index (0x50E8B4, 0x516DE4) and inline the functions that take the index itself. Their own unit, so
 * Animation_Change inlines into them only. */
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

void Animation_PlayLoop(SkelAnime* skelAnime, struct AnimationHeader** animation) {
    FUN_00512ba4(skelAnime, (s32)*animation);
}

#ifdef NON_MATCHING
// Animation_PlayLoopSetSpeed by index. 4 words off: the skeleton and the animation swap r4 and r5.
void FUN_0051719c(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed) {
    Animation_Change(skelAnime, animation, playSpeed, 0.0f, FUN_00240c0c(skelAnime, animation), ANIMMODE_LOOP, 0.0f);
}
#endif

void Animation_PlayLoopSetSpeed(SkelAnime* skelAnime, struct AnimationHeader** animation, f32 playSpeed) {
    FUN_0051719c(skelAnime, *animation, playSpeed);
}
}
