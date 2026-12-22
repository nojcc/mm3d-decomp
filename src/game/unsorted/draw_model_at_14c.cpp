/* armcc 5.04 b82 matched TU. */
/* FUN_004e8554 (0x4E8554): draws the model at +0x26C with the matrix at +0x14C. FUN_004f85e4 (0x4F85E4): draws the
 * model at +0x2CC with the matrix at +0x14C. Written from the game's code. */
#include "global.h"

typedef struct Unk4E8554 {
    /* 0x0 */ char unk_0[0x14C];
    /* 0x14C */ MtxF mtx;
    /* 0x17C */ char unk_17C[0xF0];
    /* 0x26C */ void* model;
} Unk4E8554;

typedef struct Unk4F85E4 {
    /* 0x0 */ char unk_0[0x14C];
    /* 0x14C */ MtxF mtx;
    /* 0x17C */ char unk_17C[0x150];
    /* 0x2CC */ void* model;
} Unk4F85E4;

extern "C" {

void FUN_004e8554(Unk4E8554* self, PlayState* play) {
    FUN_0041245c(play, self->model, &self->mtx);
}

void FUN_004f85e4(Unk4F85E4* self, PlayState* play) {
    FUN_0041245c(play, self->model, &self->mtx);
}
}
