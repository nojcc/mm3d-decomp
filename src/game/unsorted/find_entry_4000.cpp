/* FUN_0060c204 (0x60C204): the value (+0x4) of the first of three 12-byte entries at +0x14 of an object whose class
 * has no header whose type halfword is 0x4000; the game reads through NULL when none is (callers 0x5D5C24 and
 * 0x5D5E20). The search is an inlined static helper with a placeholder name. Written from the game's code: no
 * zeldaret counterpart. */
#include "global.h"

struct Unk60C204Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ s32 value;
    /* 0x8 */ char unk_8[0x4];
};

struct Unk60C204 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk60C204Entry entries[3];
};

static Unk60C204Entry* Unk60C204_FindEntry(Unk60C204* self, u16 type) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->entries[i].type == type) {
            return &self->entries[i];
        }
    }
    return NULL;
}

extern "C" s32 FUN_0060c204(Unk60C204* self) {
    return Unk60C204_FindEntry(self, 0x4000)->value;
}
