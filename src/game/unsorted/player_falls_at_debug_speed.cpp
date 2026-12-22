/* armcc 5.04 b82 matched TU. */
/* FUN_0040e6e4 (0x40E6E4): updates the player's animation and has the player fall at a speed set by a debug value.
 * Written from the game's code. */
#include "global.h"

static inline void Update(SkelAnime* s, PlayState* play) {
    s->vfunc_20(play);
}

extern "C" {

void FUN_0040e6e4(PlayState* play, Player* player) {
    Update(&player->skelAnime, play);
    player->actor.gravity = 0.0f;
    Math_StepToF(&player->actor.velocity.y, -player->actor.terminalVelocity, -((f32)REG(68) / 100.0f));
}
}
