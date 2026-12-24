/* armcc 5.04 b82 matched TU. */
/* FUN_0012a1a0 (0x12A1A0): returns 0 when the halfword at +0x148 is 62, else whether FUN_00177ab8 returns a negative
 * value for the entrance. Written from the game's code. */
#include "global.h"

typedef struct Unk12A1A0 {
    /* 0x0 */ char unk_0[0x148];
    /* 0x148 */ u16 unk_148;
} Unk12A1A0;

extern "C" {

s32 FUN_00177ab8(u16 id); // 0x177AB8

s32 FUN_0012a1a0(Unk12A1A0* self) {
    s32 result = 0;

    if (self->unk_148 == 62) {
        return 0;
    }
    if (FUN_00177ab8((u16)gCommonData.entrance) < 0) {
        result = 1;
    }
    return result;
}
}
