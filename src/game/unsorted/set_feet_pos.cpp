/* armcc 5.04 b82 matched TU. */
/* FUN_002171b4 (0x2171B4): as mm's Actor_SetFeetPos: puts a foot at a point of its limb when the limb is that foot's.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_002171b4(Actor* actor, MtxF* mtx, s32 limbIndex, s32 leftFootIndex, Vec3f* leftFootPos, s32 rightFootIndex,
                  Vec3f* rightFootPos) {
    if (limbIndex == leftFootIndex) {
        FUN_00224540(&actor->shape.feetPos[0], mtx, leftFootPos);
    } else if (limbIndex == rightFootIndex) {
        FUN_00224540(&actor->shape.feetPos[1], mtx, rightFootPos);
    }
}
}
