/* armcc 5.04 b82 matched TU. */
/* FUN_0040e6e4 (0x40E6E4): updates the player's animation and has the player fall at a speed set by a debug value.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0040e6e4(PlayState* play, Player* player) {
    PlayerAnimation_Update(play, &player->skelAnime);
    player->actor.gravity = 0.0f;
    Math_StepToF(&player->actor.velocity.y, -player->actor.terminalVelocity, -((f32)REG(68) / 100.0f));
}
}
