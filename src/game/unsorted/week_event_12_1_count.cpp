/* armcc 5.04 b82 matched TU. */
/* FUN_0052a6d0 (0x52A6D0): adds 1 to the low 4 bits of the halfword at +0x1C when week event flag 12, 0x01 is set, and
 * returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk52A6D0 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u16 unk_1C;
} Unk52A6D0;

extern "C" {

s32 FUN_0052a6d0(Unk52A6D0* self) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(12, 0x01))) {
        self->unk_1C = (self->unk_1C & ~0xF) | ((self->unk_1C & 0xF) + 1);
    }
    return 1;
}
}
