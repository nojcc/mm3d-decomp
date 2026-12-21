/* FUN_001c4b6c (0x1C4B6C): whether the word at +0xC of the entry at +0x170 of an object whose class has no header
 * equals its +0x17C, or equals its +0x180 with the entry's byte at +8 set (0x1B6C40 and EnJso_TellHint call it).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk1C4B6CEntry {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0xC */ s32 unk_C;
};

struct Unk1C4B6C {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk1C4B6CEntry* unk_170;
    /* 0x174 */ char unk_174[0x8];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 unk_180;
};

extern "C" bool FUN_001c4b6c(Unk1C4B6C* self) {
    Unk1C4B6CEntry* entry = self->unk_170;

    return (entry->unk_C == self->unk_17C) || ((entry->unk_C == self->unk_180) && entry->unk_8);
}
