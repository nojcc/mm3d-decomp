// The class whose vtable address point is 0x63AB8C (header at 0x63AB84). Slot 5 hands its current entry (unk_74 of
// the 0x24-byte entries at 0x50) a file block and the count at its 0x3C, through 0x5C3950. No assert string names it.
#ifndef MM3D_CLASS_0063AB8C_H
#define MM3D_CLASS_0063AB8C_H

#include "global.h"

struct Unk63AB8CBlock {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ u16 count;
};

struct Unk63AB8CEntry {
    void FUN_005c3950(u16 count, Unk63AB8CBlock* block); // 0x5C3950

    /* 0x00 */ char unk_00[0x24];
}; // size = 0x24

struct Unk63AB8C {
    void FUN_005c3934(Unk63AB8CBlock* block); // [5] 0x5C3934

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x4C];
    /* 0x50 */ Unk63AB8CEntry* entries;
    /* 0x54 */ char unk_54[0x20];
    /* 0x74 */ s32 current;
};

#endif
