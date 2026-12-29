// The object FUN_0016a218 copies blocks of command words from. No string names the class, so the names are
// placeholders.
#ifndef MM3D_UNK_16A218_H
#define MM3D_UNK_16A218_H

#include "global.h"

struct Unk16A218 {
    /* 0x000 */ char unk_00[0x2];
    /* 0x002 */ u8 unk_02; // the third block is copied only when set
    /* 0x003 */ char unk_03[0xB];
    /* 0x00E */ u8 unk_0E; // the first block is copied only when set
    /* 0x00F */ char unk_0F[0x19];
    /* 0x028 */ u32 unk_028[0x84];
    /* 0x238 */ u32 unk_238[0x84];
    /* 0x448 */ u32 unk_448[0x84];
    /* 0x658 */ u32 unk_658[0x106];
    /* 0xA70 */ u32 unk_A70[0x106];
}; // size = 0xE88 (at least)

extern "C" u32* FUN_0016a218(const Unk16A218* self, u32* commands); // 0x16A218: returns the end

#endif
