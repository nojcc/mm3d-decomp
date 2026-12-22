/* armcc 5.04 b82 matched TU. */
/* FUN_004ab500 (0x4AB500): draws the model at +0x208 with the matrix at +0x14C, then calls FUN_004ab534. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk4AB500 {
    /* 0x0 */ char unk_0[0x14C];
    /* 0x14C */ MtxF mtx;
    /* 0x17C */ char unk_17C[0x8C];
    /* 0x208 */ void* model;
} Unk4AB500;

extern "C" {

void FUN_004ab534(Unk4AB500* self, PlayState* play); // 0x4AB534

void FUN_004ab500(Unk4AB500* self, PlayState* play) {
    FUN_001fe898(self->model, &self->mtx);
    FUN_0020a898(self->model, 1);
    FUN_004ab534(self, play);
}
}
