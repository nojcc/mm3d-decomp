/* armcc 5.04 b82 matched TU. */
/* FUN_002201d0 (0x2201D0): sets an actor's cylinder at +0x1F8 as an attack collider (CollisionCheck_SetAT).
 * Written from the game's code. */
#include "global.h"

typedef struct Unk2201D0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
} Unk2201D0;

extern "C" {

void FUN_002201d0(Actor* thisx, PlayState* play) {
    Unk2201D0* self = (Unk2201D0*)thisx;

    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
}
}
