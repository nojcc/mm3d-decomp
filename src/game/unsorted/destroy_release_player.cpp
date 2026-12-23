/* armcc 5.04 b82 matched TU. */
/* FUN_002e7688 (0x2E7688): frees the two cylinders, lets go of the player it holds and frees the skeleton. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk2E7688 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ ColliderCylinder collider1;
    /* 0x254 */ ColliderCylinder collider2;
    /* 0x2AC */ char unk_2AC[0x1E4];
    /* 0x490 */ SkelAnime skelAnime;
} Unk2E7688;

extern "C" {

void FUN_002e7688(Actor* thisx, PlayState* play) {
    Unk2E7688* self = (Unk2E7688*)thisx;
    Player* player;

    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    player = GET_PLAYER(play);
    if (player != NULL && player->actor.parent == thisx) {
        player->actor.parent = NULL;
        player->stateFlags2 &= ~0x80;
    }
    FUN_001fd148(&self->skelAnime);
}
}
