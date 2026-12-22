/* armcc 5.04 b82 matched TU. */
/* FUN_0017ff7c (0x17FF7C): the first word of entry N (16 bytes each) of the array at +0xC, where N is the word at
 * +0x34, or 0 when that is -1. FUN_0017ff94 (0x17FF94): the first word of entry N (16 bytes each) of the array at
 * +0xC, where N is the word at +0x20, or 0 when that is -1. Written from the game's code. */
#include "global.h"

typedef struct Unk17FF7CEntry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ char unk_4[0xC];
} Unk17FF7CEntry;

typedef struct Unk17FF7C {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ Unk17FF7CEntry* entries;
    /* 0x10 */ char unk_10[0x24];
    /* 0x34 */ s32 index;
} Unk17FF7C;

typedef struct Unk17FF94Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ char unk_4[0xC];
} Unk17FF94Entry;

typedef struct Unk17FF94 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ Unk17FF94Entry* entries;
    /* 0x10 */ char unk_10[0x10];
    /* 0x20 */ s32 index;
} Unk17FF94;

extern "C" {

u32 FUN_0017ff7c(Unk17FF7C* self) {
    if (self->index == -1) {
        return 0;
    }
    return self->entries[self->index].unk_0;
}

u32 FUN_0017ff94(Unk17FF94* self) {
    if (self->index == -1) {
        return 0;
    }
    return self->entries[self->index].unk_0;
}
}
