/* armcc 5.04 b82 matched TU. */
/* FUN_003d6c5c (0x3D6C5C): sets up its collider, its flags by its params and the object its params pick. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk3D6C5C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x1];
    /* 0x251 */ u8 unk_251;
    /* 0x254 */ void* unk_254;
} Unk3D6C5C;

extern "C" {

void FUN_003d6c5c(Actor* thisx, PlayState* play) {
    Unk3D6C5C* self = (Unk3D6C5C*)thisx;

    Actor_ProcessInitChain(thisx, D_006862C0);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &D_006862C4);
    if (thisx->params != 3) {
        thisx->flags |= 0x4000000;
        if (thisx->params == 1) {
            thisx->flags |= 0x20000;
        }
    }
    self->unk_251 = 30;
    u8 indices[] = { 13, 43, 128, 84, 13 };
    FUN_001f4fec(thisx, play, &self->unk_254, indices[thisx->params], 0);
    thisx->unk_020[0] |= 8;
}
}
