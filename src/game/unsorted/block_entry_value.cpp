/* armcc 5.04 b82 matched TU. */
/* FUN_0015a98c: looks an id up in the block at +0x3C of the object it is given and returns what 0x16A3F8 finds for
 * the entry, or 0 when there is none; called from 0x1C66FC. Written from the game's code; no assert string names the
 * file. 0x1806E0, inside the row at 0x1806D8, has the same shape with another callee in place of 0x16A3F8. */
#include "global.h"

extern "C" {
// Returns the entry of the block whose id (kind 1 in the top byte, an index below) it is given, or NULL.
void* FUN_00198de0(void* block, u32 id); // 0x198DE0
// Returns the word found for the entry's key at +0x14, or -1.
s32 FUN_0016a3f8(void* entry); // 0x16A3F8
}

struct Unk15A98C {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ void* block;
};

extern "C" {
s32 FUN_0015a98c(Unk15A98C* self, u32 id) {
    void* entry = FUN_00198de0(self->block, id);

    if (entry != NULL) {
        return FUN_0016a3f8(entry);
    }
    return 0;
}
}
