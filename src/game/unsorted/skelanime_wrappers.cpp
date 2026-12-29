/* armcc 5.04 b82 matched TU. */
/* Calls of one slot of an actor's skeleton (SkelAnime, include/z3Dactor.h). FUN_00370a8c (0x370A8C) calls slot 5,
 * which frees the skeleton. No assert string names the file. */
#include "global.h"

extern "C" {

s32 FUN_004cfab0(SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(NULL);
}

s32 FUN_004cfac0(SkelAnime* skelAnime, f32 frame, f32 arg2) {
    return FUN_0022dc64(skelAnime, frame, arg2);
}

s32 FUN_00315444(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex) {
    s32 ret = SubS_ChangeAnimationByInfoS(skelAnime, animationInfo, animIndex);

    // The game has a store in each branch.
    if (animationInfo[animIndex].animation == (struct AnimationHeader*)14) {
        skelAnime->unk_89 = true;
    } else {
        skelAnime->unk_89 = false;
    }
    return ret;
}

s32 FUN_00224424(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    CsabResource* anim = skelAnime->vfunc_18(animation);

    if (anim == NULL) {
        return -1;
    }
    return ((CsabAnim*)((char*)anim->file + anim->file->animOffset))->frameCount;
}

s16 FUN_00240c0c(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    return FUN_00224424(skelAnime, animation);
}

#ifdef NON_MATCHING
// FUN_00228fcc and FUN_00219ac4 (mm's PlayerAnimation_PlayOnceSetSpeed and PlayLoopSetSpeed, the skeleton first):
// in the inlined FUN_00224424 the game holds the file in r3 and adds the offset to it (ldr r3, [r0, #4];
// ldr r0, [r3, #0x20]; add r0, r0, r3), where armcc reuses r0 and r1. That is all of
// FUN_00219ac4's 3 words; FUN_00228fcc also saves d8 in another place.
void FUN_00228fcc(SkelAnime* skelAnime, PlayState* play, s32 animIndex, f32 playSpeed) {
    struct AnimationHeader* animation = (struct AnimationHeader*)animIndex;

    skelAnime->vfunc_1C(play, animation, ANIMMODE_ONCE, playSpeed, 0.0f, FUN_00224424(skelAnime, animation), 0.0f);
}

void FUN_00219ac4(SkelAnime* skelAnime, PlayState* play, s32 animIndex, f32 playSpeed) {
    PlayerAnimation_Change(play, skelAnime, animIndex, playSpeed, 0.0f,
                           FUN_00224424(skelAnime, (struct AnimationHeader*)animIndex), ANIMMODE_LOOP, 0.0f);
}
#endif

void FUN_00370a8c(SkelAnime* self, PlayState* play) {
    self->vfunc_14();
}
}
