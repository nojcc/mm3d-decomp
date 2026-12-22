/* armcc 5.04 b82 matched TU. */
/* FUN_00182288 (0x182288): returns 1 with no object, 14 when FUN_00199ec8 finds nothing for its word at +4 or the
 * result has nothing at +0x10, 20 when FUN_001976ac fails on that, else 0. Written from the game's code. */
#include "global.h"

typedef struct Unk182288Entry {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ void* unk_10;
} Unk182288Entry;

typedef struct Unk182288 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk182288;

extern "C" {

Unk182288Entry* FUN_00199ec8(u32 id); // 0x199EC8
s32 FUN_001976ac(void* p);            // 0x1976AC

s32 FUN_00182288(Unk182288* self) {
    Unk182288Entry* entry;

    if (self == NULL) {
        return 1;
    }
    entry = FUN_00199ec8(self->unk_4);
    if (entry == NULL || entry->unk_10 == NULL) {
        return 14;
    }
    if (FUN_001976ac(entry->unk_10) == 0) {
        return 20;
    }
    return 0;
}
}
