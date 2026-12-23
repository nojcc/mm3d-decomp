/* armcc 5.04 b82 matched TU. */
/* FUN_00247908 (0x247908): places the actor's focus at the limb 8. Written from the game's code. */
#include "global.h"

extern "C" {

static inline void Mtx_MultZero(MtxF* mtx, Vec3f* dest) {
    Vec3f zero;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    FUN_00224540(dest, mtx, &zero);
}

void FUN_00247908(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 8) {
        Mtx_MultZero(mtx, &thisx->focus.pos);
    }
}
}
