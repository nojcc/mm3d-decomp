/* armcc 5.04 b82 matched TU. */
/* FUN_0056d150 (0x56D150): as mm's EnAObj_Idle: once talked to, moves to FUN_005681fc; else offers to talk when the
 * player is in front, or behind when the parameters are 1. Written from the game's code. */
#include "game/actors/En_A_Obj/z_en_a_obj.h"

extern "C" {

void FUN_0056d150(EnAObj* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_005681fc;
    } else {
        s16 yawDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
        s32 absYawDiff = ABS_ALT(yawDiff);

        if ((absYawDiff < 0x2800) || ((self->actor.params == 1) && (absYawDiff > 0x5800))) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }
    }
}
}
