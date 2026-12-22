/* armcc 5.04 b82 matched TU. */
/* FUN_006122f8 (0x6122F8): bit 0 of the byte at +0x84 of the object at +0x17C. Written from the game's code. */
#include "global.h"

typedef struct Unk6122F8Sub {
    /* 0x0 */ char unk_0[0x84];
    /* 0x84 */ u8 unk_84;
} Unk6122F8Sub;

typedef struct Unk6122F8 {
    /* 0x0 */ char unk_0[0x17C];
    /* 0x17C */ Unk6122F8Sub* unk_17C;
} Unk6122F8;

extern "C" {

u32 FUN_006122f8(Unk6122F8* self) {
    return self->unk_17C->unk_84 & 1;
}
}
