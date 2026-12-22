/* armcc 5.04 b82 matched TU. */
/* FUN_0017e218 (0x17E218): clears the bytes at +0x91 and +0x90. Written from the game's code. */
#include "global.h"

typedef struct Unk17E218 {
    /* 0x00 */ char unk_00[0x90];
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
} Unk17E218;

extern "C" {

void FUN_0017e218(Unk17E218* self) {
    self->unk_91 = 0;
    self->unk_90 = 0;
}
}
