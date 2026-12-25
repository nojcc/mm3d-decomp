// The class whose vtable address point is 0x63B5FC (a second class derived from 0x63B5C4, beside 0x63B564). It holds an
// array of 0x340-byte entries at 0x240, counted at 0x210. No assert string names it.
#ifndef MM3D_CLASS_0063B5FC_H
#define MM3D_CLASS_0063B5FC_H

#include "grezzo/class_0063b564.h"

extern "C" {
// Called on each entry's object when the class is torn down; unread.
void FUN_001d0d28(void* obj); // 0x1D0D28
// Releases each entry's object; unread.
void FUN_001d0cc0(void* obj); // 0x1D0CC0
// Gives an entry's first object back to the pool at unk_064; unread.
void FUN_001cc864(void* pool, void* obj); // 0x1CC864
}

// A guarded function-local static object; FUN_005d4a44 unregisters an object from it.
struct Unk19405C {
    static Unk19405C* FUN_0019405c(); // 0x19405C
    void FUN_005d4a44(void* obj);     // 0x5D4A44
};

struct Unk63B5FCEntry {
    /* 0x000 */ void* unk_000;
    /* 0x004 */ char unk_004[0x2C];
    /* 0x030 */ void* unk_030;
    /* 0x034 */ char unk_034[0x30C];
}; // size = 0x340

struct Unk63B5FC : Unk63B5C4 {
    void FUN_005d97cc();          // [1] 0x5D97CC
    void FUN_005d93dc();          // [3] 0x5D93DC
    void FUN_005d9454(bool flag); // [4] 0x5D9454

    /* 0x044 */ Unk1D0F1C unk_044;
    /* 0x050 */ u8 unk_050;
    /* 0x051 */ char unk_051[0x1];
    /* 0x052 */ u8 unk_052;
    /* 0x053 */ char unk_053[0x1];
    /* 0x054 */ s8 unk_054;
    /* 0x055 */ u8 unk_055;
    /* 0x056 */ char unk_056[0xA];
    /* 0x060 */ void* unk_060;
    /* 0x064 */ void* unk_064;
    /* 0x068 */ char unk_068[0x1A8];
    /* 0x210 */ u32 count;
    /* 0x214 */ char unk_214[0x4];
    /* 0x218 */ Unk63B5FCEntry entries[1];
};

#endif
