/* armcc 5.04 b82 matched TU. */
/* FUN_003fbfb0 (0x3FBFB0): clears the byte at +0x544 of D_007781D8 and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk7781D8 {
    /* 0x000 */ char unk_000[0x544];
    /* 0x544 */ u8 unk_544;
} Unk7781D8;

extern "C" {

extern Unk7781D8 D_007781D8;

s32 FUN_003fbfb0(void) {
    D_007781D8.unk_544 = false;
    return true;
}
}
