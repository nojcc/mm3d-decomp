// The class whose vtable address point is 0x63BCF0. Slot 19 sets two flag bits from a resource's header; slot 21 adds
// up the size of its buffers. No assert string names it.
#ifndef MM3D_CLASS_0063BCF0_H
#define MM3D_CLASS_0063BCF0_H

#include "grezzo/class_0063bbb4.h"

extern "C" {
// A count read from the resource's header (through obj + 4 and the offset at + 0x2C).
s32 FUN_0015a9bc(void* obj); // 0x15A9BC
}

struct Unk63BCF0ResCount {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 count;
};

struct Unk63BCF0ResTable {
    /* 0x00 */ Unk63BCF0ResCount* unk_00;
};

struct Unk63BCF0Res {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ Unk63BCF0ResTable* unk_1C;
};

struct Unk63BCF0 {
    void FUN_005eabb0(Unk63BBB4Shape* shape); // [19] 0x5EABB0: as Unk63BBB4::vfunc_64
    u32 FUN_00610878();                       // [21] 0x610878

    /* 0x000 */ void* vtable;
    /* 0x004 */ Unk63BCF0Res* res;
    /* 0x008 */ char unk_008[0xC];
    /* 0x014 */ void* unk_014;
    /* 0x018 */ char unk_018[0x20];
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ u32 unk_03C;
    /* 0x040 */ char unk_040[0x4];
    /* 0x044 */ s32 unk_044;
    /* 0x048 */ char unk_048[0xF8];
    /* 0x140 */ u32 flags;
};

#endif
