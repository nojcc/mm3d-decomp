// The class whose vtable address point is 0x63BD58 (header at 0x63BD50). No assert string names it. It derives from
// Unk63BC9C: its destructor (0x5EAEC4) clears its four fields and calls that class's, its slots 11 to 13 call that
// class's (armlink's --branchnop left them as NOPs falling into those), and slot 14 is that class's.
#ifndef MM3D_CLASS_0063BD58_H
#define MM3D_CLASS_0063BD58_H

#include "grezzo/class_0063bc9c.h"

struct Unk63BD58 : Unk63BC9C {
    virtual ~Unk63BD58();                                       // [0] 0x5EAEC4, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3); // [11] 0x5E8B78: Unk63BC9C's, a tail call
    virtual void vfunc_30();                                    // [12] 0x5E8B60: Unk63BC9C's, a tail call
    virtual void vfunc_34();                                    // [13] 0x5E8754: Unk63BC9C's, a tail call
    virtual void vfunc_3C(void* arg1, void* arg2, s32 level);   // [15] 0x5EE568: updates the parts, then level * 6

    /* 0x24C */ char unk_24C[0x14C];
    /* 0x398 */ void* unk_398;
    /* 0x39C */ void* unk_39C[3]; // handed to FUN_005e89e4 with their index
};

extern "C" {
void FUN_005e89e4(Unk63BD58* self, void* part, s32 index, void* arg2, s32 level); // 0x5E89E4
}

#endif
