/* armcc 5.04 b82 matched TU. */
/* FUN_001449a8 (0x1449A8): sets bit 0x02 of the word at +0x14 of entry N (0x18 bytes each) of the array at +0x30.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1449A8Entry {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u32 unk_14;
} Unk1449A8Entry;

typedef struct Unk1449A8 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ Unk1449A8Entry entries[1];
} Unk1449A8;

extern "C" {

void FUN_001449a8(Unk1449A8* self, s32 index) {
    self->entries[index].unk_14 |= 2;
}
}
