/* armcc 5.04 b82 matched TU. */
/* FUN_006150a8 (0x6150A8): bit 1 of the byte at +0x34 of the object at +0x2D4, or 1 when there is none. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk6150A8Sub {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ u8 unk_34_0 : 1;
    /* 0x34 */ u8 unk_34_1 : 1;
} Unk6150A8Sub;

typedef struct Unk6150A8 {
    /* 0x0 */ char unk_0[0x2D4];
    /* 0x2D4 */ Unk6150A8Sub* unk_2D4;
} Unk6150A8;

extern "C" {

u32 FUN_006150a8(Unk6150A8* self) {
    if (self->unk_2D4 != NULL) {
        return self->unk_2D4->unk_34_1;
    }
    return 1;
}
}
