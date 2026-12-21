// The class whose vtable address point is 0x63AA3C (header at 0x63AA34). No assert string names it; Package.cpp is an
// unreliable attribution of its constructor (0x15039C), which sets the two u16 at +4 and +6 to 0xFFFF and clears the
// rest. Its destructor (0x5C3DD8), the vtable's only slot, stores the vtable again and calls 0x150298.
#ifndef MM3D_CLASS_0063AA3C_H
#define MM3D_CLASS_0063AA3C_H

#include "global.h"

struct Unk63AA3C {
    Unk63AA3C();          // 0x15039C
    virtual ~Unk63AA3C(); // [0] 0x5C3DD8; [1] (deleting) is 0

    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ void* unk_14;
    /* 0x18 */ void* unk_18;
    /* 0x1C */ void* unk_1C;
    /* 0x20 */ void* unk_20;
}; // size = 0x24 (at least)

#endif
