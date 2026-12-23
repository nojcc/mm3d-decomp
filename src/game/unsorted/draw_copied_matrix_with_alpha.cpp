/* armcc 5.04 b82 matched TU. */
/* FUN_00498f9c (0x498F9C): draws the model with its alpha. Written from the game's code. */
#include "global.h"

typedef struct Unk498F9C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
    /* 0x1FC */ char unk_1FC[0x20];
    /* 0x21C */ f32 alpha;
} Unk498F9C;

extern "C" {

void FUN_00498f9c(Unk498F9C* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0020eac4((struct Model*)self->model, 4, 0, 1.0f, 1.0f, 1.0f, self->alpha);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
