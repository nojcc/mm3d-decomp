/* armcc 5.04 b82 matched TU. */
/* FUN_0012d0b8 (0x12D0B8): frees the entries in use, and says whether all of them went. Written from the game's code.
 */
#include "global.h"

struct Unk12D0B8 {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 count;
    /* 0x12 */ char unk_12[0xA];
    /* 0x1C */ LayoutProjectEntry* entries;
};

extern "C" {

s32 FUN_0012d0b8(Unk12D0B8* self) {
    s32 ok = 1;
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->entries[i].state == 2 || self->entries[i].state == 1) {
            ok &= FUN_00161b7c(&self->entries[i]);
        }
    }
    return ok;
}
}
