/* armcc 5.04 b82 matched TU. */
/* FUN_003cd220 (0x3CD220): draws the model at +0xAA4 of its fourth argument with the matrix its third points to, for
 * limb 8 when the word at +0xACC is 3. FUN_00532d60 (0x532D60): draws the model at +0x284 of its fourth argument
 * with the matrix its third points to, for limb 1 while week event flag 87, 0x02 is clear. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk3CD220 {
    /* 0x0 */ char unk_0[0xAA4];
    /* 0xAA4 */ void* model;
    /* 0xAA8 */ char unk_AA8[0x24];
    /* 0xACC */ s32 unk_ACC;
} Unk3CD220;

typedef struct Unk532D60 {
    /* 0x0 */ char unk_0[0x284];
    /* 0x284 */ void* model;
} Unk532D60;

extern "C" {

void FUN_003cd220(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3CD220* self) {
    if (self->unk_ACC == 3 && limbIndex == 8) {
        FUN_001fe898(self->model, mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00532d60(PlayState* play, s32 limbIndex, MtxF* mtx, Unk532D60* self) {
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(87, 0x02)) && limbIndex == 1) {
        FUN_001fe898(self->model, mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
