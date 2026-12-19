// The class whose vtable address point is 0x63ABB0 (header at 0x63ABA8), with three more vtable pointers at 0x04,
// 0x08 and 0x0C (its constructor, 0x120DDC, stores all four). Slot 5 (0x5C5D9C) reads counts from a file header and
// allocates its tables; slots 0 and 1 read them. No assert string names it.
#ifndef MM3D_CLASS_0063ABB0_H
#define MM3D_CLASS_0063ABB0_H

#include "global.h"

struct Unk63ABB0Entry {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x4];
}; // size = 0x8

struct Unk63ABB0Group {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 first; // the group's first index in unk_28
    /* 0x04 */ char unk_04[0x4];
}; // size = 0x8

struct Unk63ABB0 {
    void* FUN_0060aee4(s32 index);            // [0] 0x60AEE4: unk_20[index]'s pointer
    void* FUN_0060aebc(s32 group, s32 index); // [1] 0x60AEBC: the group's index-th entry of unk_28

    /* 0x00 */ void* vtable;
    /* 0x04 */ void* vtables[3];
    /* 0x10 */ char unk_10[0x10];
    /* 0x20 */ Unk63ABB0Entry* unk_20;
    /* 0x24 */ Unk63ABB0Group* groups;
    /* 0x28 */ void** unk_28;
};

#endif
