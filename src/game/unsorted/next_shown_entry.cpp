/* armcc 5.04 b82 matched TU. */
/* FUN_005f1790 (0x5F1790): moves the selection to the next entry that is shown, and returns whether there was one.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5F1790 {
    /* 0x000 */ char unk_000[0x2C4];
    /* 0x2C4 */ s32 index;
    /* 0x2C8 */ char unk_2C8[0x8];
    /* 0x2D0 */ s32 count;
    /* 0x2D4 */ char unk_2D4[0x4];
    /* 0x2D8 */ u8 isShown[5];
    /* 0x2DD */ bool showAll;
} Unk5F1790;

extern "C" {

bool FUN_005f1790(Unk5F1790* self) {
    s32 i;

    if (self->count >= 2) {
        for (i = self->index + 1; i < self->count; i++) {
            if (self->isShown[i] != 0 || self->showAll != false) {
                FUN_005f0c34(self, i);
                return true;
            }
        }
    }
    return false;
}
}
