/* armcc 5.04 b82 matched TU. */
/* FUN_0015550c (0x15550C): returns the 0x5C-byte entry of the array at +0x1C that FUN_0016a300's low 24 bits pick.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk15550CEntry {
    /* 0x00 */ char unk_00[0x5C];
} Unk15550CEntry;

typedef struct Unk15550C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ char unk_8[0x14];
    /* 0x1C */ Unk15550CEntry* entries;
} Unk15550C;

extern "C" {

u32 FUN_0016a300(void* p); // 0x16A300

Unk15550CEntry* FUN_0015550c(Unk15550C* self) {
    return &self->entries[FUN_0016a300(self->unk_4) & 0xFFFFFF];
}
}
