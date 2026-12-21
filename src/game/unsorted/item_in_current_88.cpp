/* FUN_0021b404 (0x21B404): pointer index of the array at +0x88 of an object whose class has no header, when index is
 * below the count of its current entry (the 16-byte entry at +0xC that +0x48 indexes; none for -1), else NULL
 * (0x200E64 and 0x403FF8 call it). The count is read through an inline getter. Written from the game's code: no
 * zeldaret counterpart. */
#include "global.h"

struct Unk21B404Entry {
    /* 0x0 */ u32 count;
    /* 0x4 */ char unk_4[0xC];
}; // size = 0x10

struct Unk21B404 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk21B404Entry* entries;
    /* 0x10 */ char unk_10[0x38];
    /* 0x48 */ s32 current;
    /* 0x4C */ char unk_4C[0x3C];
    /* 0x88 */ void** items;

    u32 GetCount() const {
        if (current == -1) {
            return 0;
        }
        return entries[current].count;
    }
};

extern "C" void* FUN_0021b404(Unk21B404* self, u32 index) {
    void* item = NULL;

    if (index < self->GetCount()) {
        item = self->items[index];
    }
    return item;
}
