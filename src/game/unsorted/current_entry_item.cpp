/* FUN_0060a720 (0x60A720): item <index> of the array at +0x98 of an object whose class has no header, or NULL when
 * index is not below the count of its current 16-byte entry (+0x58 indexes +0xC; -1 means none, count 0)
 * (callers 0x3F6C5C and 0x484974). FUN_0060a7a4 (0x60A7A4) does the same with the index at +0x54 and the array at
 * +0x94 (callers 0x3C5F64 and 0x493AB8). The comparison is reversed (count > index), as Grezzo often writes them.
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk60A720Entry {
    /* 0x0 */ u32 count;
    /* 0x4 */ char unk_4[0xC];
};

struct Unk60A720 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk60A720Entry* entries;
    /* 0x10 */ char unk_10[0x44];
    /* 0x54 */ s32 current2;
    /* 0x58 */ s32 current;
    /* 0x5C */ char unk_5C[0x38];
    /* 0x94 */ void** items2;
    /* 0x98 */ void** items;
};

extern "C" void* FUN_0060a720(Unk60A720* self, u32 index) {
    void* item = NULL;
    u32 count;

    if (self->current == -1) {
        count = 0;
    } else {
        count = self->entries[self->current].count;
    }
    if (count > index) {
        item = self->items[index];
    }
    return item;
}

extern "C" void* FUN_0060a7a4(Unk60A720* self, u32 index) {
    void* item = NULL;
    u32 count;

    if (self->current2 == -1) {
        count = 0;
    } else {
        count = self->entries[self->current2].count;
    }
    if (count > index) {
        item = self->items2[index];
    }
    return item;
}
