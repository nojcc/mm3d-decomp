// The class whose vtable address point is 0x63BE8C (header at 0x63BE84). No assert string names it. It derives from
// Unk63BC9C: its slots 11 to 13 call that class's, and slot 14 is that class's (0x5E856C). Slot 15 (0x5EC04C) is its
// own.
#ifndef MM3D_CLASS_0063BE8C_H
#define MM3D_CLASS_0063BE8C_H

#include "grezzo/class_0063bc9c.h"

struct Unk63BE8C : Unk63BC9C {
    virtual ~Unk63BE8C();                                       // [0] 0x5EC0F0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3); // [11] 0x5EC0EC
    virtual void vfunc_30();                                    // [12] 0x5EC0E8
    virtual void vfunc_34();                                    // [13] 0x5EC048
    virtual void vfunc_3C(void* arg1, void* arg2, s32 level);   // [15] 0x5EC04C: updates the parts, then level * 6

    /* 0x24C */ char unk_24C[0x14C];
    /* 0x398 */ void* unk_398;
    /* 0x39C */ void* unk_39C[3]; // handed to FUN_005e87f0 with their index
};

extern "C" {
void FUN_005e87f0(Unk63BE8C* self, void* part, s32 index, void* arg2, s32 level); // 0x5E87F0
}

#endif
