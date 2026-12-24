// The object that the class at vtable 0x63B148 (Unk63B148, include/z3Daudio.h) builds in its slot 4.
#ifndef MM3D_CLASS_0063B148_H
#define MM3D_CLASS_0063B148_H

#include "global.h"

extern "C" void FUN_005d5784(void* arg, Unk63B148* owner); // 0x5D5784: stores arg at +0x180 under the lock at +0x184

struct Unk63B148Child {
    // 0x5D4EF0
    Unk63B148Child(void* parent, s32 arg2, s32 arg3, void (*callback)(void*, Unk63B148*), Unk63B148* owner);

    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ u8 unk_50; // set when it was built
    /* 0x51 */ char unk_51[0x3];
}; // size = 0x54

#endif
