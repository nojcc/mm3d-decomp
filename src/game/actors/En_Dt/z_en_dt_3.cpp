/* armcc 5.04 b82 matched TU. */
/* FUN_00442db4 (0x442DB4): turns the head to the player and offers to talk, with another message for one mask. Written
 * from the game's code. */
#include "game/actors/En_Dt/z_en_dt.h"

extern "C" {

void FUN_00442db4(Actor* thisx, PlayState* play) {
    EnDt* self = (EnDt*)thisx;
    s32 yaw = ABS_ALT((s16)(thisx->yawTowardsPlayer - thisx->world.rot.y));
    self->headRotTarget.y = 0;
    if (yaw < 20000) {
        self->headRotTarget.y = thisx->yawTowardsPlayer - thisx->world.rot.y;
        if (self->headRotTarget.y > 10000) {
            self->headRotTarget.y = 10000;
        } else if (self->headRotTarget.y < -10000) {
            self->headRotTarget.y = -10000;
        }
    }
    if (Actor_TalkOfferAccepted(thisx, (struct GameState*)play)) {
        self->state = 5;
        self->actionFunc = FUN_00442cb0;
        return;
    }
    if ((gCommonData.save.weekEventReg[63] & 0x80) && Player_GetMask(play) == 2) {
        thisx->textId = 0x2368;
    }
    Actor_OfferTalk(thisx, play, 150.0f);
}
}
