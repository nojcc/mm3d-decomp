/* armcc 5.04 b82 matched TU. */
/* FUN_0025f55c (0x25F55C): plays the sounds of a spin attack without magic, and goes away unless the player is charging
 * one. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0025f55c(Actor* thisx, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->stateFlags2 & 0x20000) {
        if (player->meleeWeaponAnimation >= 33) {
            FUN_00226094(&player->actor.world.pos, 0x100020A);
            FUN_00226094(&player->actor.world.pos, 0x10001FF);
        }
    } else if (player->stateFlags1 & 0x1000) {
        return;
    }
    Actor_Kill(thisx);
}
}
