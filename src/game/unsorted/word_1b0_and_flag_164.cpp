/* armcc 5.04 b82 matched TU. */
/* FUN_005e7900 (0x5E7900): stores a value in the words at +0x1B0 by index, and whether it is not 0 in the bytes at
 * +0x164. Written from the game's code. */
#include "global.h"

typedef struct Unk5E7900 {
    /* 0x000 */ char unk_000[0x164];
    /* 0x164 */ u8 unk_164[4];
    /* 0x168 */ char unk_168[0x48];
    /* 0x1B0 */ s32 unk_1B0[4];
} Unk5E7900;

extern "C" {

void FUN_005e7900(Unk5E7900* self, s32 index, u8 value) {
    self->unk_1B0[index] = value;
    if (value != 0) {
        value = 1;
    }
    self->unk_164[index] = value;
}
}
