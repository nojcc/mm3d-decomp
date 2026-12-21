/* armcc 5.04 b82 matched TU. */
/* FUN_001332f8: stores its argument and clears a count, a table of 20 pointers and the word after it (callers 0x106700
 * and 0x12A7AC). Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk1332F8 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ void* unk_08[20];
    /* 0x58 */ u32 unk_58;
};

extern "C" {

void FUN_001332f8(Unk1332F8* self, u32 arg1) {
    s32 i;

    self->unk_00 = arg1;
    self->unk_04 = 0;
    for (i = 0; i < 20; i++) {
        self->unk_08[i] = NULL;
    }
    self->unk_58 = 0;
}
}
