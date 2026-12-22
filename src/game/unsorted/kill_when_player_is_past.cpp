/* armcc 5.04 b82 matched TU. */
/* FUN_0049bfb4 (0x49BFB4): removes the actor once the player is past it on a set week event, and keeps the smallest z
 * of those removed. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0049bfb4(Actor* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    if ((gCommonData.save.weekEventReg[30] & 1) && player->actor.world.pos.z < self->world.pos.z) {
        if (D_00788800.z > self->world.pos.z) {
            CopyF32(&D_00788800.x, &self->world.pos.x);
            CopyF32(&D_00788800.y, &self->world.pos.y);
            CopyF32(&D_00788800.z, &self->world.pos.z);
        }
        Actor_Kill(self);
    }
}
}
