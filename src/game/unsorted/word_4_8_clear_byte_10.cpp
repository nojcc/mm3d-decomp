/* armcc 5.04 b82 matched TU. */
/* FUN_005e2a04 (0x5E2A04): stores its argument at +4 and +8 and clears the byte at +0x10. Written from the game's code.
 */
#include "global.h"

typedef struct Unk5E2A04 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ u8 unk_10;
} Unk5E2A04;

extern "C" {

void FUN_005e2a04(Unk5E2A04* self, u32 value) {
    self->unk_04 = value;
    self->unk_10 = 0;
    self->unk_08 = value;
}
}
