// The class whose vtable address point is 0x63BC30 (header at 0x63BC28, offset 0 and no type info). No assert string
// names it. Slot 0 reads the system tick (svc 0x28), so the class has no virtual destructor in slot 0.
#ifndef MM3D_CLASS_0063BC30_H
#define MM3D_CLASS_0063BC30_H

#include "global.h"

struct Unk63BC30 {
    virtual void vfunc_00(); // [0] 0x5E56B8
    virtual void vfunc_04(); // [1] 0x5E6B68
    virtual void vfunc_08(); // [2] 0x5E57B8
    virtual void vfunc_0C(); // [3] 0x5E5678: counts timer down, restarts it at 2 when FUN_0061c08c turns on
    virtual s32 vfunc_10();  // [4] 0x124DE8: FUN_00124df0 on unk_D4

    /* 0x04 */ char unk_04[0xC1];
    /* 0x0C5 */ s8 state; // FUN_0061c08c's last result
    /* 0x0C6 */ s8 timer;
    /* 0x0C7 */ char unk_C7[0xD];
    /* 0x0D4 */ char unk_D4[0x1C]; // an object that starts with an OsCriticalSection (FUN_00124df0 leaves it)
};

extern "C" {
s8 FUN_0061c08c(void);       // 0x61C08C
s32 FUN_00124df0(void* obj); // 0x124DF0
}

#endif
