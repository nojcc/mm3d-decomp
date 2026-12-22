/* armcc 5.04 b82 matched TU. */
/* FUN_00136290 (0x136290): whether any of the words at +4, +0x10 and +0x1C is set. Written from the game's code. */
#include "global.h"

typedef struct Unk136290 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ char unk_8[0x8];
    /* 0x10 */ void* unk_10;
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ void* unk_1C;
} Unk136290;

extern "C" {

bool FUN_00136290(Unk136290* self) {
    return self->unk_4 != NULL || self->unk_10 != NULL || self->unk_1C != NULL;
}
}
