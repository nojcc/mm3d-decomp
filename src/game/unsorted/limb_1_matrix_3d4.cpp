/* armcc 5.04 b82 matched TU. */
/* FUN_00247c7c (0x247C7C): calls FUN_0022cd1c with its third argument and the matrix at +0x3D4 when its second argument
 * is 1. Written from the game's code. */
#include "global.h"

typedef struct Unk247C7C {
    /* 0x0 */ char unk_0[0x3D4];
    /* 0x3D4 */ MtxF mtx;
} Unk247C7C;

extern "C" {

void FUN_00247c7c(Unk247C7C* self, s32 limb, MtxF* mf) {
    if (limb == 1) {
        FUN_0022cd1c(mf, &self->mtx);
    }
}
}
