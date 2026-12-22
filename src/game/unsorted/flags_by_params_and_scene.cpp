/* armcc 5.04 b82 matched TU. */
/* FUN_003a89c0 (0x3A89C0): initializes the actor, with other flags for some kinds and in scene 80. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_003a89c0(Actor* thisx, PlayState* play) {
    Actor_ProcessInitChain(thisx, D_006855B4);
    if (thisx->params == 11 || thisx->params == 12) {
        thisx->flags |= 0x20;
    }
    if (thisx->params == 2) {
        thisx->cullingVolumeScale = 6700.0f;
    }
    if (play->sceneNum == 80) {
        thisx->flags &= ~0x400000;
    }
}
}
