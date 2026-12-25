/* armcc 5.04 b82 matched TU. */
/* FUN_00166cc4 (0x166CC4): hands the block at +0x4C to FUN_00156568 to release, and forgets it. 0x170338 calls it for
 * each of an array's entries. Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063ba7c.h"

typedef struct Unk166CC4 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ void* unk_4C;
    /* 0x50 */ char unk_50[0x8];
} Unk166CC4; // size = 0x58

extern "C" {

void FUN_00166cc4(Unk166CC4* self) {
    if (self->unk_4C != NULL) {
        FUN_00156568(FUN_001d6f7c(), self->unk_4C);
        self->unk_4C = NULL;
    }
}
}
