/* armcc 5.04 b82 matched TU. */
/* FUN_003b289c (0x3B289C): frees the actor's collider, its two models and its pair. Written from the game's code. */
#include "global.h"

struct ModelPair;
typedef struct Unk3B289C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ char unk_254[0x5C];
    /* 0x2B0 */ void* slots[2];
    /* 0x2B8 */ char unk_2B8[0x4];
    /* 0x2BC */ ModelPair* pair;
    /* 0x2C0 */ void* model;
} Unk3B289C;

extern "C" {

void FUN_003b289c(Unk3B289C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004ff040(self, 2, self->slots);
    if (self->model != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->model);
        self->model = NULL;
    }
    if (self->pair != NULL) {
        FUN_005efcec(self->pair);
        FUN_001dace8(D_0072F7F0, self->pair);
        self->pair = NULL;
    }
}
}
