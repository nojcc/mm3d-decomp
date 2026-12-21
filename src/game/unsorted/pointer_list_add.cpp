/* armcc 5.04 b82 matched TU. */
/* FUN_00224104 appends a pointer to a list: a count at +0x4 and up to 256 pointers after it (FUN_001b3094 keeps such
 * lists 0x408 bytes apart). The append is the list's own inline method on the sub-object at +0x4, which gives the
 * game's base-register writeback. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk224104List {
    /* 0x000 */ s32 count;
    /* 0x004 */ void* items[256];

    void Add(void* item) {
        items[count++] = item;
    }
};

struct Unk224104 {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ Unk224104List list;
};

extern "C" void FUN_00224104(Unk224104* self, void* item) {
    self->list.Add(item);
}
