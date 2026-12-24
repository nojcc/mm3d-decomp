/* armcc 5.04 b82 matched TU. */
/* FUN_005f16f4 (0x5F16F4): moves to the nearest earlier entry that is shown. Written from the game's code. */
#include "global.h"

typedef struct Unk5F16F4 {
    /* 0x000 */ char unk_000[0x2C4];
    /* 0x2C4 */ s32 index;
    /* 0x2C8 */ char unk_2C8[0x8];
    /* 0x2D0 */ s32 count;
    /* 0x2D4 */ char unk_2D4[0x4];
    /* 0x2D8 */ u8 shown[5];
    /* 0x2DD */ bool all;
} Unk5F16F4;

extern "C" {

bool FUN_005f16f4(Unk5F16F4* self) {
    s32 i;

    if (self->count >= 2) {
        for (i = self->index - 1; i >= 0; i--) {
            if (self->shown[i] != 0 || self->all != false) {
                FUN_005f0c34(self, i);
                return true;
            }
        }
    }
    return false;
}
}
