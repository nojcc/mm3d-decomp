/* armcc 5.04 b82 matched TU. */
/* FUN_004d1748 (0x4D1748): turns the limb 3 by the shape's rotation. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_004d1748(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 3) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(-thisx->shape.rot.x));
    }
    return 0;
}
}
