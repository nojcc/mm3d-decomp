/* armcc 5.04 b82 matched TU. */
/* FUN_00474f74 (0x474F74): draws the actor's model at its alpha. Written from the game's code. */
#include "global.h"

typedef struct Unk474F74 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model;
    /* 0x1FC */ char unk_1FC[0x2];
    /* 0x1FE */ s16 alpha;
} Unk474F74;

extern "C" {

void FUN_00474f74(struct Actor* thisx, struct PlayState* play) {
    Unk474F74* self = (Unk474F74*)thisx;

    FUN_0020eac4(self->model, 4, 0, 0.0f, 0.0f, 0.0f, self->alpha / 255.0f);
    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
}
