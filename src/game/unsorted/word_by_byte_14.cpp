/* armcc 5.04 b82 matched TU. */
/* FUN_00136164 (0x136164): the first word at +0x18, or when the byte at +0x14 is 1, the one of two the low bit of
 * the byte at +0x15 does not pick. FUN_001807e0 (0x1807E0): the first word at +0x1C, or when the byte at +0x18 is 1,
 * the one of two the low bit of the byte at +0x19 does not pick. Written from the game's code. */
#include "global.h"

typedef struct Unk136164 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ s8 unk_15;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ u32 unk_18[2];
} Unk136164;

typedef struct Unk1807E0 {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ s8 unk_19;
    /* 0x1A */ char unk_1A[0x2];
    /* 0x1C */ u32 unk_1C[2];
} Unk1807E0;

extern "C" {

u32 FUN_00136164(Unk136164* self) {
    if (self->unk_14 != 1) {
        return self->unk_18[0];
    }
    return self->unk_18[1 & ~self->unk_15];
}

u32 FUN_001807e0(Unk1807E0* self) {
    if (self->unk_18 != 1) {
        return self->unk_1C[0];
    }
    return self->unk_1C[1 & ~self->unk_19];
}
}
