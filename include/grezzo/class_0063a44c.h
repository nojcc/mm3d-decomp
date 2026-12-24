// The class whose vtable address point is 0x63A44C (header at 0x63A444). No assert string names it. FUN_00175a88
// (0x175A88) holds the one instance, 0x71B000, the object func_00179AE8 fills lanes of. Its constructor (0x112CFC)
// clears +4, +8, +0xC and +0x34; its destructor (0x112D20) resets the vtable and calls 0x112AF4. include/z3Dlayout.h
// declares the same object as gLayoutDrawManager, with the layout typed LayoutDrawManager there (its queues), though
// LayoutDrawManager_Get returns another object (0x6B35B0, vtable 0x63CD08).
#ifndef MM3D_CLASS_0063A44C_H
#define MM3D_CLASS_0063A44C_H

#include "global.h"

struct Unk63A44C {
    Unk63A44C();          // 0x112CFC
    virtual ~Unk63A44C(); // [0] 0x112D20; [1] (deleting), [2] and [3] are 0

    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ char unk_10[0x24];
    /* 0x34 */ void* unk_34;
    /* 0x38 */ char unk_38[0xC560];
}; // size = 0xC598: the same file's next object is at 0x727598

#endif
