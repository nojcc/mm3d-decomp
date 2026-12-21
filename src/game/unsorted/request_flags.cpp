/* armcc 5.04 b82 matched TU. */
/* FUN_001c1184 sets the byte at +0xA, and the byte at +0x8 too when the pointer at +0xC is set; called from 0x191ED8,
 * 0x59AE2C, 0x5AEE9C and 0x5F6B70. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk1C1184 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x1];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B[0x1];
    /* 0x0C */ void* unk_0C;
};

extern "C" void FUN_001c1184(Unk1C1184* self) {
    if (self->unk_0C != NULL) {
        self->unk_08 = true;
    }
    self->unk_0A = true;
}
