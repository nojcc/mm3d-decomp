/* armcc 5.04 b82 matched TU. */
/* FUN_0026e4a4 (0x26E4A4): calls FUN_0012a3b4 on the model at +0x20C with the halfword at +0x1FC, sets its matrix from
 * +0x14C and draws it. Written from the game's code. */
#include "global.h"

typedef struct Unk26E4A4 {
    /* 0x000 */ char unk_000[0x14C];
    /* 0x14C */ MtxF mtx;
    /* 0x17C */ char unk_17C[0x80];
    /* 0x1FC */ s16 unk_1FC;
    /* 0x1FE */ char unk_1FE[0xE];
    /* 0x20C */ void* model;
} Unk26E4A4;

extern "C" {

void FUN_0012a3b4(void* model, s16 value); // 0x12A3B4

void FUN_0026e4a4(Unk26E4A4* self) {
    FUN_0012a3b4(self->model, self->unk_1FC);
    FUN_001fe898(self->model, &self->mtx);
    FUN_0020a898(self->model, 0);
}
}
