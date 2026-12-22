/* armcc 5.04 b82 matched TU. */
/* FUN_00112f58 (0x112F58): calls FUN_00112e9c on each of the count at +0x10 0x7C-byte entries at +0x1C. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk112F58Entry {
    /* 0x00 */ char unk_00[0x7C];
} Unk112F58Entry;

typedef struct Unk112F58 {
    /* 0x0 */ char unk_0[0x10];
    /* 0x10 */ u16 count;
    /* 0x12 */ char unk_12[0xA];
    /* 0x1C */ Unk112F58Entry* entries;
} Unk112F58;

extern "C" {

void FUN_00112e9c(Unk112F58Entry* entry); // 0x112E9C

void FUN_00112f58(Unk112F58* self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        FUN_00112e9c(&self->entries[i]);
    }
}
}
