/* armcc 5.04 b82 matched TU. */
/* FUN_0017bfa4: the 0x5C-byte entry of the object's array at +0x1C for a handle's low 24 bits; called four times from
 * 0x120CB8. Written from the game's code; no assert string names the file. */
#include "global.h"
#include "unk_17bfa4entry.h"

struct Unk17BFA4 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ Unk17BFA4Entry* entries;
};

extern "C" Unk17BFA4Entry* FUN_0017bfa4(Unk17BFA4* self, u32 handle) {
    s32 index = handle & 0xFFFFFF; // the rest of the handle is not the index

    return &self->entries[index];
}
