/* armcc 5.04 b82 matched TU. */
/* FUN_00152070 (0x152070): the word at +0x3C times the byte at +0x55 times 0x280, plus 0x20. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk152070 {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char unk_40[0x15];
    /* 0x55 */ u8 unk_55;
} Unk152070;

extern "C" {

s32 FUN_00152070(Unk152070* self) {
    return self->unk_3C * self->unk_55 * 0x280 + 0x20;
}
}
