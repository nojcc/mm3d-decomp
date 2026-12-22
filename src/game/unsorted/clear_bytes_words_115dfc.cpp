/* armcc 5.04 b82 matched TU. */
/* FUN_00115dfc (0x115DFC): clears the bytes at +0 and +1 and the words at +0x24, +8, +4 and +0xC. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk115DFC {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x14];
    /* 0x24 */ u32 unk_24;
} Unk115DFC;

extern "C" {

void FUN_00115dfc(Unk115DFC* self) {
    self->unk_00 = 0;
    self->unk_01 = 0;
    self->unk_24 = 0;
    self->unk_08 = 0;
    self->unk_04 = 0;
    self->unk_0C = 0;
}
}
