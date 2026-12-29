// The class whose vtable address point is 0x63AB8C (header at 0x63AB84). Slot 5 hands its current entry (unk_74 of
// the 0x24-byte entries at 0x50) a file block and the count at its 0x3C, through 0x5C3950. No assert string names it.
#ifndef MM3D_CLASS_0063AB8C_H
#define MM3D_CLASS_0063AB8C_H

#include "global.h"

// armcc's keyword for a function whose floats are passed as words.
#ifndef __ARMCC_VERSION
#define __softfp
#endif

struct Unk63AB8CBlock {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ u16 count;
};

// The class at vtable 0x63AC40, which FUN_005c3890 makes an array of (LayoutClass.cpp(84)).
struct Unk63AC40 {
    Unk63AC40();
    virtual ~Unk63AC40();

    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

struct Unk63AB8CEntry {
    virtual ~Unk63AB8CEntry();

    void FUN_00150298();                                 // 0x150298: frees what it holds and clears it
    void FUN_005c3950(u16 count, Unk63AB8CBlock* block); // 0x5C3950
    __softfp void FUN_005c3890(u16 arg1, u16 arg2, void* arg3, f32 arg4, u16 arg5, s32 count, f32 arg7, void* heap,
                               f32 arg9); // 0x5C3890

    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 count;
    /* 0x14 */ Unk63AC40* items;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ void* heap;
    /* 0x20 */ f32 unk_20;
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
