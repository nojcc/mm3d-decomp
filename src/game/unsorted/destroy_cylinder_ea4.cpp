/* armcc 5.04 b82 matched TU. */
/* FUN_0037721c (0x37721C): destroys the cylinder collider at +0xEA4. Written from the game's code. */
#include "global.h"

typedef struct Unk37721C {
    /* 0x000 */ char unk_000[0xEA4];
    /* 0xEA4 */ ColliderCylinder collider;
} Unk37721C;

extern "C" {

void FUN_0037721c(Unk37721C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
}
}
