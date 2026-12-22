/* armcc 5.04 b82 matched TU. */
/* FUN_00368590 (0x368590): frees the skeleton at +0x1F8 when the actor's draw function is FUN_003d56d0. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk368590 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk368590;

extern "C" {

void FUN_003d56d0(Actor* thisx, PlayState* play); // 0x3D56D0

void FUN_00368590(Unk368590* self) {
    if (self->actor.draw == FUN_003d56d0) {
        FUN_001fd148(&self->skelAnime);
    }
}
}
