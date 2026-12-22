/* armcc 5.04 b82 matched TU. */
/* FUN_001c2564 (0x1C2564): stores its third argument in halfword N of the array at +0x10C. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1C2564 {
    /* 0x0 */ char unk_0[0x10C];
    /* 0x10C */ u16 unk_10C[1];
} Unk1C2564;

extern "C" {

void FUN_001c2564(Unk1C2564* self, s32 index, u16 value) {
    self->unk_10C[index] = value;
}
}
