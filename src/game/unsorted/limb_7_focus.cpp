/* armcc 5.04 b82 matched TU. */
/* FUN_004c3180 (0x4C3180): a PostLimbDraw: puts the actor's focus 20 units along limb 7. Written from the game's code.
 */
#include "global.h"

extern "C" {

void FUN_004c3180(void* arg0, s32 limbIndex, MtxF* mtx, Actor* self) {
    if (limbIndex == 7) {
        self->focus.pos.x = mtx->mf[0][3] + mtx->mf[0][1] * 20.0f;
        self->focus.pos.y = mtx->mf[1][3] + mtx->mf[1][1] * 20.0f;
        self->focus.pos.z = mtx->mf[2][3] + mtx->mf[2][1] * 20.0f;
    }
}
}
