/* armcc 5.04 b82 matched TU. */
/* FUN_004e0c0c (0x4E0C0C): draws the model at +0x280 with the matrix at +0x14C, when there is one. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk4E0C0C {
    /* 0x0 */ char unk_0[0x14C];
    /* 0x14C */ MtxF mtx;
    /* 0x17C */ char unk_17C[0x104];
    /* 0x280 */ void* model;
} Unk4E0C0C;

extern "C" {

void FUN_004e0c0c(Unk4E0C0C* self, PlayState* play) {
    if (self->model != NULL) {
        FUN_0041245c(play, self->model, &self->mtx);
    }
}
}
