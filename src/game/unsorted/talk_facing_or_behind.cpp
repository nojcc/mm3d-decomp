/* armcc 5.04 b82 matched TU. */
/* FUN_0056d150 (0x56D150): as mm's EnAObj_Idle: once talked to, moves to FUN_005681fc; else offers to talk when the
 * player is in front, or behind when the parameters are 1. Written from the game's code. */
#include "global.h"

typedef struct Unk56D150 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void (*actionFunc)(struct Unk56D150* self, PlayState* play);
} Unk56D150;

extern "C" {

void FUN_0056d150(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    Unk56D150* self = (Unk56D150*)thisx;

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
