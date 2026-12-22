/* armcc 5.04 b82 matched TU. */
/* FUN_001cc680 (0x1CC680): stores its first argument at +0x1C and the sum of both at +0x20. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1CC680 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
} Unk1CC680;

extern "C" {

void FUN_001cc680(Unk1CC680* self, u32 start, u32 size) {
    self->unk_1C = start;
    self->unk_20 = self->unk_1C + size;
}
}
