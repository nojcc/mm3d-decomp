// The class whose vtable address point is 0x63B148 (header at 0x63B140): slot 0 is 0x1403C8, slot 2 0x60C940, slot 4
// (0x5D571C) builds an Unk63B148Child in the caller's memory, slot 5 0x60C824. No assert string names it.
#ifndef MM3D_CLASS_0063B148_H
#define MM3D_CLASS_0063B148_H

#include "global.h"

struct Unk63B148;

extern "C" void FUN_005d5784(void* arg, Unk63B148* owner); // 0x5D5784: stores arg at +0x180 under the lock at +0x184

struct Unk63B148Child {
    // 0x5D4EF0
    Unk63B148Child(void* parent, s32 arg2, s32 arg3, void (*callback)(void*, Unk63B148*), Unk63B148* owner);

    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ u8 unk_50; // set when it was built
    /* 0x51 */ char unk_51[0x3];
}; // size = 0x54

struct Unk63B148 {
    virtual void vfunc_00(); // [0] 0x1403C8
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0x60C940
    virtual void vfunc_0C(); // [3] 0
    // [4] 0x5D571C: builds an Unk63B148Child in mem when the object is ready and size is enough; NULL if not
    virtual Unk63B148Child* vfunc_10(void* mem, u32 size, s32 arg2, s32 arg3);

    /* 0x004 */ char unk_004[0x118];
    /* 0x11C */ char unk_11C[0x64]; // passed to each child
    /* 0x180 */ void* unk_180;      // FUN_005d5784 stores it under the lock
    /* 0x184 */ OsCriticalSection cs;
    /* 0x190 */ u8 unk_190; // set when children can be built
};

#endif
