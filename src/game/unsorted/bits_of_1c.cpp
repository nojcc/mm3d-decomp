/* armcc 5.04 b82 matched TU. */
/* FUN_0060a640 (0x60A640): bit 1 of the byte at +0x1C. FUN_0060a9a8 (0x60A9A8): bit 9 of the halfword at +0x1C.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk60A640 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u8 unk_1C_0 : 1;
    /* 0x1C */ u8 unk_1C_1 : 1;
} Unk60A640;

typedef struct Unk60A9A8 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u16 unk_1C_0 : 9;
    /* 0x1C */ u16 unk_1C_9 : 1;
} Unk60A9A8;

extern "C" {

u32 FUN_0060a640(Unk60A640* self) {
    return self->unk_1C_1;
}

u32 FUN_0060a9a8(Unk60A9A8* self) {
    return self->unk_1C_9;
}
}
