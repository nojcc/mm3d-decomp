/* armcc 5.04 b82 matched TU. */
/* FUN_00232048 (0x232048): stores 5 at +0x20, the byte at +8 of D_006A0158 at +8, its second argument at +9 and its
 * next three at +0xC. FUN_002320e0 (0x2320E0): stores 4 at +0x20, the byte at +8 of D_006A0158 at +8, its second
 * argument at +9 and its next three at +0xC. Written from the game's code. */
#include "global.h"

typedef struct Unk232048Global {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk232048Global;

typedef struct Unk232048 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ char unk_A[0x2];
    /* 0xC */ u32 unk_C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u8 type;
} Unk232048;

extern "C" {

extern Unk232048Global D_006A0158;

void FUN_00232048(Unk232048* self, u8 arg1, u32 a, u32 b, u32 c) {
    self->type = 5;
    self->unk_8 = D_006A0158.unk_8;
    self->unk_9 = arg1;
    self->unk_C = a;
    self->unk_10 = b;
    self->unk_14 = c;
}

extern Unk232048Global D_006A0158;

void FUN_002320e0(Unk232048* self, u8 arg1, u32 a, u32 b, u32 c) {
    self->type = 4;
    self->unk_8 = D_006A0158.unk_8;
    self->unk_9 = arg1;
    self->unk_C = a;
    self->unk_10 = b;
    self->unk_14 = c;
}
}
