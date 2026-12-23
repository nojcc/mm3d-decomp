/* armcc 5.04 b82 matched TU. */
/* FUN_004ae884 (0x4AE884): turns to the player with a sound while its value is above zero. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk4AE884Part {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} Unk4AE884Part;
typedef struct Unk4AE884 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x4BC4];
    /* 0x4DBC */ Unk4AE884Part part;
} Unk4AE884;

extern "C" {

void FUN_004ae884(Unk4AE884* self, PlayState* play) {
    Unk4AE884Part* part = &self->part;

    if (part->unk_10 > 0.0f) {
        Player* player;

        Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x10009E5);
        player = GET_PLAYER(play);
        f32 dx = player->actor.world.pos.x - self->actor.world.pos.x;
        f32 dz = player->actor.world.pos.z - self->actor.world.pos.z;

        Math_ApproachS(&self->actor.world.rot.y, Math_Atan2S(dx, dz), 5, 3000);
    }
}
}
