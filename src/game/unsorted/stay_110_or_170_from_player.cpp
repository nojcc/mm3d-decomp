/* armcc 5.04 b82 matched TU. */
/* FUN_004196cc (0x4196CC): keeps the actor 110 or 170 in front of the player, nearer while the player is on the ground.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk4196CCFunc)(Unk4196CC* self, PlayState* play);

struct Unk4196CC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk4196CCFunc actionFunc;
    /* 0x288 */ char p;
    /* 0x289 */ u8 unk_289;
    /* 0x28A */ char unk_28A[0x81E];
    /* 0xAA8 */ f32 distance;
}; // size = 0xAAC

extern "C" {

void FUN_004196cc(Unk4196CC* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distance;
    if (self->unk_289 != 0 && self->actionFunc == FUN_0027a3c0) {
        distance = self->actor.parent->xzDistToPlayer;
    } else {
        if ((player->meleeWeaponState == 0 || player->meleeWeaponAnimation >= 33) &&
            player->actor.world.pos.y - player->actor.floorHeight < 1.0f) {
            Math_StepToF(&self->distance, 110.0f, 3.0f);
        } else {
            Math_StepToF(&self->distance, 170.0f, 10.0f);
        }
        distance = self->distance;
    }
    self->actor.world.pos.x = player->actor.world.pos.x + distance * Math_SinS(self->actor.shape.rot.y + 0x8000);
    self->actor.world.pos.z = player->actor.world.pos.z + distance * Math_CosS(self->actor.shape.rot.y + 0x8000);
}
}
