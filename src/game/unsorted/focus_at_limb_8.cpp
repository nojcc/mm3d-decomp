/* armcc 5.04 b82. FUN_00247908 is NON_MATCHING: see the comment on it. */
/* FUN_00247908 (0x247908): places the actor's focus at the limb 8. Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off. It matches with the zero vector multiplied in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void FUN_00247908(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 8) {
        Vec3f zero;

        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        FUN_00224540(&thisx->focus.pos, mtx, &zero);
    }
}
#endif
}
