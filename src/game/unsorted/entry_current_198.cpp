/* FUN_005f5370 (0x5F5370): whether the entry at +0x198 of an object whose class has no header has one of the ids at
 * +0x1B8 or +0x1C0 (entry +0xC) and its byte at +0x8 set (callers 0x5A7814 and 0x5A7D00 OcarinaScreen_Update).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5F5370Entry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
};

struct Unk5F5370 {
    /* 0x000 */ char unk_000[0x198];
    /* 0x198 */ Unk5F5370Entry* unk_198;
    /* 0x19C */ char unk_19C[0x1C];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ char unk_1BC[0x4];
    /* 0x1C0 */ s32 unk_1C0;
};

extern "C" bool FUN_005f5370(Unk5F5370* self) {
    Unk5F5370Entry* entry = self->unk_198; // all three tests are of this entry

    return ((entry->unk_0C == self->unk_1B8) || (entry->unk_0C == self->unk_1C0)) && entry->unk_08;
}
