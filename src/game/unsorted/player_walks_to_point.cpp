/* armcc 5.04 b82 matched TU. */
/* FUN_004ac618 (0x4AC618): turns the player to a point and walks there, filling the screen in one kind of room.
 * FUN_004ed5d4 (0x4ED5D4): has the player walk to a point 180 units ahead. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004ac618(PlayState* play, Player* player) {
    player->stateFlags1 &= ~0x2000000;
    s16 yaw = Math_Vec3f_Yaw(&player->actor.world.pos, &player->unk_3A0);
    player->actor.world.rot.y = yaw;
    player->actor.shape.rot.y = yaw;
    player->yaw = yaw;
    if (player->speedXZ <= 0.0f) {
        player->speedXZ = 0.1f;
    } else {
        player->speedXZ = CLAMP_MAX(player->speedXZ, 2.5f);
    }
    if (player->transformation != 4 && play->roomType == 5) {
        R_PLAY_FILL_SCREEN_ON = 45;
        R_PLAY_FILL_SCREEN_R = 255;
        R_PLAY_FILL_SCREEN_G = 255;
        R_PLAY_FILL_SCREEN_B = 255;
        R_PLAY_FILL_SCREEN_ALPHA = 0;
        Audio_PlaySfx(0x10007A0);
    }
}

#ifdef NON_MATCHING
// 14 words off. It matches with the point worked out in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_004ed5d4(PlayState* play, Player* player) {
    player->speedXZ = 2.5f;
    player->unk_3A0.x = player->actor.world.pos.x + 180.0f * Math_SinS(player->actor.shape.rot.y);
    player->unk_3A0.z = player->actor.world.pos.z + 180.0f * Math_CosS(player->actor.shape.rot.y);
}
#endif
}
