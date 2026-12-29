/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00222064 (0x222064) and FUN_004e7848 (0x4E7848), which has the same bytes: make an actor's skeleton from its
 * object's archive and start its first animation. SetupSkelAnime is what FUN_004c3b88 does. Written from the game's
 * code. */
#include "z3Dactor.h"
#include "global.h"
#include <new>

#ifdef NON_MATCHING
// 45 words off each: the arguments are kept in other registers.
static inline s32 SetupSkelAnime(ZARInfo* zarInfo, PlayState* play, SkelAnime* skelAnime, void* cmb, void* arg4,
                                 struct AnimationHeader* animation, SkelJoint* jointTable, SkelJoint* morphTable,
                                 s32 limbCount) {
    new (skelAnime) SkelAnime();
    skelAnime->vfunc_0C(zarInfo, play, cmb, arg4, animation, jointTable, morphTable, limbCount);
    return 0;
}

extern "C" {

s32 FUN_00222064(Actor* actor, PlayState* play, SkelAnime* skelAnime, s32 skeleton, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable, s32 limbCount) {
    ZARInfo* zarInfo = Actor_GetObjectZARInfo(actor, play);
    void* cmb = ZARInfo_GetCMBByIndex(zarInfo, skeleton, 1);

    return SetupSkelAnime(zarInfo, play, skelAnime, cmb, actor->unk_17C, (struct AnimationHeader*)animation, jointTable,
                          morphTable, limbCount);
}

s32 FUN_004e7848(Actor* actor, PlayState* play, SkelAnime* skelAnime, void* skeleton, struct AnimationHeader* animation,
                 SkelJoint* jointTable, SkelJoint* morphTable, s32 limbCount) {
    ZARInfo* zarInfo = Actor_GetObjectZARInfo(actor, play);
    void* cmb = ZARInfo_GetCMBByIndex(zarInfo, (s32)skeleton, 1);

    return SetupSkelAnime(zarInfo, play, skelAnime, cmb, actor->unk_17C, animation, jointTable, morphTable, limbCount);
}
}
#endif
