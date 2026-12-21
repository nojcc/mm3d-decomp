/* FUN_0013ecc8 (0x13ECC8): clears 0xB4 bytes at +0xB10 of a large object whose class has no header and sets +0xA9C
 * to +0xA78 plus 1 (0x122C00 and 0x12F1B0 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk13ECC8 {
    /* 0x000 */ char unk_000[0xA78];
    /* 0xA78 */ s32 unk_A78;
    /* 0xA7C */ char unk_A7C[0x20];
    /* 0xA9C */ s32 unk_A9C;
    /* 0xAA0 */ char unk_AA0[0x70];
    /* 0xB10 */ u32 unk_B10[45];
} Unk13ECC8;

extern "C" void FUN_0013ecc8(Unk13ECC8* self) {
    memset(self->unk_B10, 0, sizeof(self->unk_B10));
    self->unk_A9C = self->unk_A78 + 1;
}
