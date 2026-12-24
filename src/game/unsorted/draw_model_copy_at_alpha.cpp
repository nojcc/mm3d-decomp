/* armcc 5.04 b82 matched TU. */
/* FUN_0041e40c (0x41E40C): draws the actor's model at its alpha. FUN_004ce20c (0x4CE20C): draws the actor's model
 * at its alpha. Written from the game's code. */
#include "global.h"

typedef struct Unk41E40C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model;
    /* 0x1FC */ char unk_1FC[0x10];
    /* 0x20C */ u8 alpha;
} Unk41E40C;

typedef struct Unk4CE20C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6E];
    /* 0x266 */ u8 alpha;
    /* 0x267 */ char unk_267[0x5];
    /* 0x26C */ Model* model;
} Unk4CE20C;

extern "C" {

void FUN_0041e40c(Unk41E40C* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0020eac4(self->model, 4, 2, 0.0f, 0.0f, 0.0f, self->alpha / 255.0f);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_004ce20c(Unk4CE20C* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0020eac4(self->model, 4, 0, 1.0f, 1.0f, 1.0f, self->alpha / 255.0f);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
