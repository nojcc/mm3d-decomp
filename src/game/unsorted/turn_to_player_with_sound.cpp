/* armcc 5.04 b82 matched TU. */
/* FUN_004ae884 (0x4AE884): turns Twinmold to the player with a sound while its animation plays. Written from the
 * game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_004ae884(Boss02* self, PlayState* play) {
    SkelAnimeUnk3C* state = &self->skelAnime.unk_3C;

    if (state->playSpeed > 0.0f) {
        Player* player;

        Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x10009E5);
        player = GET_PLAYER(play);
        f32 dx = player->actor.world.pos.x - self->actor.world.pos.x;
        f32 dz = player->actor.world.pos.z - self->actor.world.pos.z;

        Math_ApproachS(&self->actor.world.rot.y, Math_Atan2S(dx, dz), 5, 3000);
    }
}
}
