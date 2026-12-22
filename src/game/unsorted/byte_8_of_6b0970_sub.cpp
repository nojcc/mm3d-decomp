/* armcc 5.04 b82 matched TU. */
/* FUN_001d5ca8 (0x1D5CA8): returns the byte at +8 of the object at +0xC of D_006B0970. Written from the game's code. */
#include "global.h"

typedef struct Unk6B0970Sub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk6B0970Sub;

typedef struct Unk6B0970 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ Unk6B0970Sub* unk_C;
} Unk6B0970;

extern "C" {

extern Unk6B0970 D_006B0970;

u8 FUN_001d5ca8(void) {
    return D_006B0970.unk_C->unk_8;
}
}
