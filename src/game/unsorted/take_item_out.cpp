/* armcc 5.04 b82 matched TU. */
/* FUN_004ac1d4 (0x4AC1D4): takes the item out, with the animation for this form. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004ac1d4(PlayState* play, Player* player) {
    if (player->actor.id == ACTOR_EN_TEST3) {
        FUN_002246a0(player, 0x26B);
        player->stateFlags1 |= PLAYER_STATE1_400;
    }
    s32 anim = 108;
    f32 speed = -2.0f;

    if (player->transformation == PLAYER_FORM_DEKU) {
        speed = 0.0f;
        anim = 0x271;
    } else if (player->modelAnimType != 0) {
        anim = 109;
    }
    FUN_00208db4(play, player, anim, speed);
}
}
