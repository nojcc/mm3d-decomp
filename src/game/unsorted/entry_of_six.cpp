/* armcc 5.04 b82 matched TU. */
/* FUN_00610a64 returns entry `index` of the six 0x10-byte entries at +0x24C, or NULL past the end (the guard returns
 * early, as the game tests index >= 6 first). Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk610A64Entry {
    /* 0x0 */ char unk_0[0x10];
};

struct Unk610A64 {
    /* 0x000 */ char unk_000[0x24C];
    /* 0x24C */ Unk610A64Entry entries[6];
};

extern "C" Unk610A64Entry* FUN_00610a64(Unk610A64* self, s32 index) {
    if (index >= ARRAY_COUNT(self->entries)) {
        return NULL;
    }
    return &self->entries[index];
}
