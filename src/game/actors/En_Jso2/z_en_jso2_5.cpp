/* armcc 5.04 b82 matched TU. */
/* FUN_00251c20 (0x251C20): once its animation ends, turns to the player's angle and circles them. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

void FUN_00251c20(EnJso2* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Player* player = GET_PLAYER(play);

        EnJso2_ChangeAnim(self, 8);
        self->circlingAngle = player->actor.shape.rot.y;
        self->circlingAngularVelocity = 400;
        self->action = 3;
        self->isTeleporting = false;
        self->bodyCollider.base.acFlags |= AC_HARD;
        self->actionFunc = EnJso2_CirclePlayer;
    }
}
}
