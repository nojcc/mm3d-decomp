/* armcc 5.04 b82 matched TU. */
/* FUN_0022d32c (0x22D32C): sets the skeleton's animation and its last frame, when the file has that animation. Written
 * from the game's code. */
#include "global.h"

static inline s32 LastFrame(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    CsabResource* anim = skelAnime->vfunc_18(animation);

    if (anim == NULL) {
        return -1;
    }
    return ((CsabAnim*)((char*)anim->file + anim->file->animOffset))->frameCount;
}

extern "C" {

void FUN_0022d32c(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    skelAnime->unk_3C.animation = animation;
    if (skelAnime->zarInfo != NULL && skelAnime->vfunc_18(animation) != NULL) {
        f32 endFrame = LastFrame(skelAnime, animation);

        skelAnime->unk_3C.endFrame = endFrame;
        skelAnime->unk_3C.animLength = endFrame + 1.0f;
    }
}
}
