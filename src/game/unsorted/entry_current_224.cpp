/* FUN_005f7ff8 (0x5F7FF8): whether the entry at +0x224 of an object whose class has no header has the id at +0x230
 * (entry +0xC) and its byte at +0x8 set (callers 0x5A763C OcarinaScreen_Draw and 0x5A7D00 OcarinaScreen_Update).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5F7FF8Entry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
};

struct Unk5F7FF8 {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ Unk5F7FF8Entry* unk_224;
    /* 0x228 */ char unk_228[0x8];
    /* 0x230 */ s32 unk_230;
};

extern "C" bool FUN_005f7ff8(Unk5F7FF8* self) {
    return (self->unk_224->unk_0C == self->unk_230) && self->unk_224->unk_08;
}
