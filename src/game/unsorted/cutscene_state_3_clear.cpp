/* armcc 5.04 b82 matched TU. */
/* FUN_0046bb58 (0x46BB58): when the cutscene state is 3, clears the cutscene context's byte at +0x265 and returns 1,
 * else returns 0. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_0046bb58(PlayState* play) {
    CutsceneContext* csCtx = &play->csCtx;

    if (csCtx->state == 3) {
        csCtx->unk_265[0] = 0;
        return true;
    }
    return false;
}
}
