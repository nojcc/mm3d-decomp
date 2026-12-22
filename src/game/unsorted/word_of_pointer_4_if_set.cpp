/* armcc 5.04 b82 matched TU. */
/* FUN_001806a4 (0x1806A4): the word the pointer at +4 points to when the byte at +0xC is set, else 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1806A4 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32* unk_4;
    /* 0x8 */ char unk_8[0x4];
    /* 0xC */ u8 unk_C;
} Unk1806A4;

extern "C" {

u32 FUN_001806a4(Unk1806A4* self) {
    if (!self->unk_C) {
        return 0;
    }
    return *self->unk_4;
}
}
