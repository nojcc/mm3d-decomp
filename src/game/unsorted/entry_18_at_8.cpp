/* armcc 5.04 b82 matched TU. */
/* FUN_001c0f40 (0x1C0F40): the address of entry N (0x18 bytes each) of the array at +8. Written from the game's code.
 */
#include "global.h"

typedef struct Unk1C0F40Entry {
    /* 0x00 */ char unk_00[0x18];
} Unk1C0F40Entry;

typedef struct Unk1C0F40 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk1C0F40Entry* entries;
} Unk1C0F40;

extern "C" {

Unk1C0F40Entry* FUN_001c0f40(Unk1C0F40* self, s32 index) {
    return &self->entries[index];
}
}
