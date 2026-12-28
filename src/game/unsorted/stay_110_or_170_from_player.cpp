/* armcc 5.04 b82 matched TU. */
/* FUN_004196cc (0x4196CC): keeps the actor 110 or 170 in front of the player, nearer while the player is on the ground.
 * It's mm's EnPoSisters_MatchPlayerXZ. Written from the game's code. */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void FUN_004196cc(EnPoSisters* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distance;
    if (self->megCloneId != POE_SISTERS_MEG_REAL && self->actionFunc == FUN_0027a3c0) {
        distance = self->actor.parent->xzDistToPlayer;
    } else {
        if ((player->meleeWeaponState == 0 || player->meleeWeaponAnimation >= 33) &&
            player->actor.world.pos.y - player->actor.floorHeight < 1.0f) {
            Math_StepToF(&self->megDistToPlayer, 110.0f, 3.0f);
        } else {
            Math_StepToF(&self->megDistToPlayer, 170.0f, 10.0f);
        }
        distance = self->megDistToPlayer;
    }
    self->actor.world.pos.x = player->actor.world.pos.x + distance * Math_SinS(self->actor.shape.rot.y + 0x8000);
    self->actor.world.pos.z = player->actor.world.pos.z + distance * Math_CosS(self->actor.shape.rot.y + 0x8000);
}
}
