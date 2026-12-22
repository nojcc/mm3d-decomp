/* armcc 5.04 b82 matched TU. */
/* FUN_00412448 (0x412448): draws the model at +0x254 with the matrix at +0x14C (FUN_0041245c). Written from the
 * game's code. */
#include "global.h"

typedef struct Unk412448 {
    /* 0x000 */ char unk_000[0x14C];
    /* 0x14C */ MtxF unk_14C;
    /* 0x17C */ char unk_17C[0xD8];
    /* 0x254 */ void* unk_254;
} Unk412448;

extern "C" {

void FUN_00412448(Unk412448* self, PlayState* play) {
    FUN_0041245c(play, self->unk_254, &self->unk_14C);
}
}
