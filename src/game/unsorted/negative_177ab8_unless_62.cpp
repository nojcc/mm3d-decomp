/* armcc 5.04 b82 matched TU. */
/* FUN_0012a1a0 (0x12A1A0): returns 0 when the halfword at +0x148 is 62, else whether FUN_00177ab8 returns a negative
 * value for the low half of D_007781D8's word at +0x518. Written from the game's code. */
#include "global.h"

typedef struct Unk12A1A0 {
    /* 0x0 */ char unk_0[0x148];
    /* 0x148 */ u16 unk_148;
} Unk12A1A0;

typedef struct Unk7781D8 {
    /* 0x0 */ char unk_0[0x518];
    /* 0x518 */ u32 unk_518;
} Unk7781D8;

extern "C" {

extern Unk7781D8 D_007781D8;
s32 FUN_00177ab8(u16 id); // 0x177AB8

s32 FUN_0012a1a0(Unk12A1A0* self) {
    s32 result = 0;

    if (self->unk_148 == 62) {
        return 0;
    }
    if (FUN_00177ab8((u16)D_007781D8.unk_518) < 0) {
        result = 1;
    }
    return result;
}
}
