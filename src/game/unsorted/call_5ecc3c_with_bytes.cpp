/* armcc 5.04 b82 matched TU. */
/* FUN_005e6818 (0x5E6818): calls FUN_005ecc3c with itself, the halfwords at +0xD4 and +0xD6 and the signed bytes at
 * +0xD8 to +0xDB, +0xD2 and +0xD3. Written from the game's code. */
#include "global.h"

typedef struct Unk5E6818 {
    /* 0x0 */ char unk_0[0xD2];
    /* 0xD2 */ s8 unk_D2;
    /* 0xD3 */ s8 unk_D3;
    /* 0xD4 */ u16 unk_D4;
    /* 0xD6 */ u16 unk_D6;
    /* 0xD8 */ s8 unk_D8;
    /* 0xD9 */ s8 unk_D9;
    /* 0xDA */ s8 unk_DA;
    /* 0xDB */ s8 unk_DB;
} Unk5E6818;

extern "C" {

void FUN_005ecc3c(Unk5E6818* self, u16 a, u16 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h); // 0x5ECC3C

void FUN_005e6818(Unk5E6818* self) {
    FUN_005ecc3c(self, self->unk_D4, self->unk_D6, self->unk_D8, self->unk_D9, self->unk_DA, self->unk_DB, self->unk_D2,
                 self->unk_D3);
}
}
