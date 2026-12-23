/* armcc 5.04 b82 matched TU. */
/* FUN_001f3f5c (0x1F3F5C): puts the negative of an id in the first free slot. Written from the game's code. */
#include "global.h"

struct Unk1F3F5CEntry {
    s16 id;
    char p[0xAA];
};
struct Unk1F3F5C {
    u8 count;
    char p[3];
    Unk1F3F5CEntry entries[36];
};

extern "C" {

s32 FUN_001f3f5c(Unk1F3F5C* self, s16 id) {
    s32 i;
    for (i = 0; i < self->count; i++) {
        if (self->entries[i].id == 0) {
            self->entries[i].id = -id;
            return i;
        }
    }
    for (; i < 36; i++) {
        if (self->entries[i].id == 0) {
            self->entries[i].id = -id;
            self->count = i + 1;
            return i;
        }
    }
    return -1;
}
}
