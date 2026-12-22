/* armcc 5.04 b82 matched TU. */
/* FUN_005e7d24 (0x5E7D24): stores its second argument at +0x4FC and copies the matrix its third points to into +0x540.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5E7D24 {
    /* 0x0 */ char unk_0[0x4FC];
    /* 0x4FC */ u32 unk_4FC;
    /* 0x500 */ char unk_500[0x40];
    /* 0x540 */ MtxF mtx;
} Unk5E7D24;

extern "C" {

void FUN_005e7d24(Unk5E7D24* self, u32 value, MtxF* mtx) {
    self->unk_4FC = value;
    FUN_001fe8a0(&self->mtx, mtx);
}
}
