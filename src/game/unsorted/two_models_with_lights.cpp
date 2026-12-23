/* armcc 5.04 b82 matched TU. */
/* FUN_004d5fe0 (0x4D5FE0): draws its two models with the lights of the actor. Written from the game's code. */
#include "global.h"

typedef struct Unk4D5FE0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x20];
    /* 0x218 */ void* model1;
    /* 0x21C */ void* model2;
} Unk4D5FE0;

extern "C" {

void FUN_004d5fe0(Unk4D5FE0* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    FUN_005e80a4(FUN_001f26c8(self->model1), self->actor.unk_17C);
    if (self->model1 != NULL) {
        FUN_001fe898(self->model1, &mtx);
        FUN_0020a898(self->model1, 0);
    }
    FUN_005e80a4(FUN_001f26c8(self->model2), self->actor.unk_17C);
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &mtx);
        FUN_0020a898(self->model2, 0);
    }
}
}
