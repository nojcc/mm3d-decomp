/* armcc 5.04 b82 matched TU. */
/* FUN_001f5764 (0x1F5764): whether any of its entries has an id. Written from the game's code. */
#include "global.h"

struct Unk1F5764Entry {
    char unk_00[0x5E];
    s16 id;
    char unk_60[0x3C];
};
struct Unk1F5764 {
    char unk_0000[0x1834];
    Unk1F5764Entry entries[36];
    u16 count;
};

extern "C" {

s32 FUN_001f5764(Unk1F5764* self, s32 id) {
    u32 count = self->count;
    s32 i;

    for (i = 0; count > i; i++) {
        Unk1F5764Entry* entry = &self->entries[i];

        if (entry->id == id) {
            return true;
        }
    }
    return false;
}
}
