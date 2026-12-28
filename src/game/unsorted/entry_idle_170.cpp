/* FUN_00610cc8 (0x610CC8): whether the entry at +0x170 of an object whose class has no header has no id (+0xC), or
 * has the id at +0x178 with its byte at +0x8 clear (callers 0x59B3EC MainScreen_Draw and 0x59BD80). Written from
 * the game's code: no zeldaret counterpart. FUN_00611208 (0x611208), on the same layout, returns whether the entry
 * exists and has the id at +0x178 (callers 0x5A58E8 and 0x5A6CB0). FUN_00610c9c (0x610C9C) returns whether the entry
 * has the id at +0x178 with its byte at +0x8 set (caller 0x59B53C). */
#include "global.h"

struct Unk610CC8Entry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x3];
    /* 0x0C */ s32 unk_0C;
};

struct Unk610CC8 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk610CC8Entry* unk_170;
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ s32 unk_178;
};

extern "C" bool FUN_00610cc8(Unk610CC8* self) {
    return (self->unk_170->unk_0C == 0) || ((self->unk_170->unk_0C == self->unk_178) && !self->unk_170->unk_08);
}

extern "C" bool FUN_00611208(Unk610CC8* self) {
    return (self->unk_170 != NULL) && (self->unk_170->unk_0C == self->unk_178);
}

extern "C" bool FUN_00610c9c(Unk610CC8* self) {
    return (self->unk_170->unk_0C == self->unk_178) && self->unk_170->unk_08;
}
