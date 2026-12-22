/* armcc 5.04 b82 matched TU. */
/* FUN_003b6174 (0x3B6174): stops the player and starts the wind fish's playback. Written from the game's code. */
#include "z_en_toto.h"

extern "C" {

s32 FUN_003b6174(EnToto* self, PlayState* play) {
    Player* player;
    Player_SetCsActionWithHaltedActors(play, NULL, 162);
    player = GET_PLAYER(play);
    player->speedXZ = 0.0f;
    player->actor.speed = 0.0f;
    FUN_0032d9e8(self->unk_BD8);
    self->timer = 6;
    return 0;
}
}
