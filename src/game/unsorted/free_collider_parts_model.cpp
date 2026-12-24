/* armcc 5.04 b82 matched TU. */
/* FUN_003e2cbc (0x3E2CBC): frees the actor's collider, parts and model, and clears its place in the play state. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk3E2CBC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCAC];
    /* 0xEA4 */ ColliderCylinder collider;
    /* 0xEFC */ char unk_EFC[0xEC];
    /* 0xFE8 */ void* parts[2];
    /* 0xFF0 */ void* a;
    /* 0xFF4 */ char unk_FF4[0x4];
    /* 0xFF8 */ void* model;
} Unk3E2CBC;

typedef struct Unk3E2CBCP {
    /* 0x00000 */ char unk_00000[0x10EF8];
    /* 0x10EF8 */ void* actors[8];
} Unk3E2CBCP;

extern "C" {

void FUN_003e2cbc(Unk3E2CBC* self, PlayState* play) {
    s32 i = (u8)self->actor.params & 7;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004ff040(&self->actor, 2, self->parts);
    FUN_004d196c(&self->actor, &self->a, NULL);
    if (self->model != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->model);
        self->model = NULL;
    }
    ((Unk3E2CBCP*)play)->actors[i] = NULL;
}
}
