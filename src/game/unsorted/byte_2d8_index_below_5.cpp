/* armcc 5.04 b82 matched TU. */
/* FUN_005f0960 (0x5F0960): stores its third argument in entry index of the byte array at +0x2D8 when index is below 5.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5F0960 {
    /* 0x000 */ char unk_000[0x2D8];
    /* 0x2D8 */ u8 unk_2D8[5];
} Unk5F0960;

extern "C" {

void FUN_005f0960(Unk5F0960* self, u32 index, u8 value) {
    if (index < 5) {
        self->unk_2D8[index] = value;
    }
}
}
