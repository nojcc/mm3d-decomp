/* armcc 5.04 b82 matched TU. */
/* FUN_003b7cdc (0x3B7CDC): spawns the actor of the song just played at the player, once. Written from the game's code.
 */
#include "global.h"

extern "C" {

void FUN_003b7cdc(PlayState* play) {
    Player* player = GET_PLAYER(play);
    MessageContext* msgCtx = &play->msgCtx;

    if (msgCtx->unk_344 <= 22 && msgCtx->unk_344 != 14 &&
        !(msgCtx->ocarinaAction >= 67 && msgCtx->ocarinaAction <= 70)) {
        msgCtx->ocarinaSongEffectActive = true;
        if (msgCtx->unk_344 == 22) {
            Actor_Spawn(&play->actorCtx, play, 165, player->actor.world.pos.x, player->actor.world.pos.y,
                        player->actor.world.pos.z, 0, 0, 0, 0, 1);
        } else {
            Actor_Spawn(&play->actorCtx, play, D_0068977E[msgCtx->unk_344], player->actor.world.pos.x,
                        player->actor.world.pos.y, player->actor.world.pos.z, 0, 0, 0, D_0068979C[msgCtx->unk_344], 1);
        }
    }
}
}
