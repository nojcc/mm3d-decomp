/* FUN_005f3c60 (0x5F3C60): whether the entry at +0x1A0 of an object whose class has no header has the id at +0x1B8
 * (entry +0xC) and its byte at +0x8 set (callers 0x594570 and 0x599A6C). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

struct Unk5F3C60Entry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
};

struct Unk5F3C60 {
    /* 0x000 */ char unk_000[0x1A0];
    /* 0x1A0 */ Unk5F3C60Entry* unk_1A0;
    /* 0x1A4 */ char unk_1A4[0x14];
    /* 0x1B8 */ s32 unk_1B8;
};

extern "C" bool FUN_005f3c60(Unk5F3C60* self) {
    return (self->unk_1A0->unk_0C == self->unk_1B8) && self->unk_1A0->unk_08;
}
