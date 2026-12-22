/* armcc 5.04 b82 matched TU. */
/* FUN_0016ae54 (0x16AE54): where N more 2-byte entries would start, from 96 back, when they fit below 85 bytes after
 * the words at +0xB68 and +0xB6C, else -1. Written from the game's code. */
#include "global.h"

typedef struct Unk16AE54 {
    /* 0x0 */ char unk_0[0xB68];
    /* 0xB68 */ u32 unk_B68;
    /* 0xB6C */ u32 unk_B6C;
} Unk16AE54;

extern "C" {

s32 FUN_0016ae54(Unk16AE54* self, u32 count) {
    u32 used = self->unk_B6C;

    if (85 - (used + self->unk_B68 * 4) < count * 2) {
        return -1;
    }
    return 96 - used - count * 2;
}
}
