/* armcc 5.04 b82 matched TU. */
/* FUN_0015a9ac (0x15A9AC): the address of entry N (0xA0 bytes each) of the array at +0x28. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk15A9ACEntry {
    /* 0x00 */ char unk_00[0xA0];
} Unk15A9ACEntry;

typedef struct Unk15A9AC {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ Unk15A9ACEntry* entries;
} Unk15A9AC;

extern "C" {

Unk15A9ACEntry* FUN_0015a9ac(Unk15A9AC* self, s32 index) {
    return &self->entries[index];
}
}
