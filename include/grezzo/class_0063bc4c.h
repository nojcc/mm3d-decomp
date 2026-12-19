// The class whose vtable address point is 0x63BC4C (header at 0x63BC44). No assert string names it. Slot 0 (0x5E6308)
// is the destructor: it drops the resource's user count. Slots 1 and 2 are 0 (--vfe).
#ifndef MM3D_CLASS_0063BC4C_H
#define MM3D_CLASS_0063BC4C_H

#include "global.h"
#include "grezzo/class_0063bbb4.h"

struct Unk63BC4CState {
    /* 0x000 */ char unk_000[0x244];
    /* 0x244 */ s32 unk_244; // slot 4 does its work only from 3 up
};

struct Unk63BC4C {
    virtual ~Unk63BC4C();    // [0] 0x5E6308, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x5E6198
    virtual void vfunc_10(); // [4] 0x5E6140

    /* 0x004 */ char unk_004[0x580];
    /* 0x584 */ void* unk_584;
    /* 0x588 */ Unk63BC4CState* unk_588;
    /* 0x58C */ Unk63BBB4Resource* res;
    /* 0x590 */ void* unk_590;
};

extern "C" {
void FUN_00132758(void* arg);       // 0x132758
void FUN_001327f0(void* arg);       // 0x1327F0
void FUN_001320c4(void* self);      // 0x1320C4
void FUN_00166da0(void* self);      // 0x166DA0
void FUN_005e5c70(Unk63BC4C* self); // 0x5E5C70
}

#endif
