// The class whose vtable address point is 0x63B3D0 (header at 0x63B3C8): most slots are 0 (--vfe removed them). Slot
// 21 (0x60C2CC) gives unk_24 while unk_18 and unk_1C are both set and otherwise asks the object at +0x14 through the
// same slot. No assert string names it.
#ifndef MM3D_CLASS_0063B3D0_H
#define MM3D_CLASS_0063B3D0_H

#include "global.h"

struct Unk63B3D0 {
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x60C2F8
    virtual void vfunc_10(); // [4] 0
    virtual void vfunc_14(); // [5] 0
    virtual void vfunc_18(); // [6] 0
    virtual void vfunc_1C(); // [7] 0
    virtual void vfunc_20(); // [8] 0
    virtual void vfunc_24(); // [9] 0x5D5504
    virtual void vfunc_28(); // [10] 0
    virtual void vfunc_2C(); // [11] 0
    virtual void vfunc_30(); // [12] 0
    virtual void vfunc_34(); // [13] 0
    virtual void vfunc_38(); // [14] 0x5D56C8
    virtual void vfunc_3C(); // [15] 0x60C318
    virtual void vfunc_40(); // [16] 0x5D5650
    virtual void vfunc_44(); // [17] 0
    virtual void vfunc_48(); // [18] 0
    virtual void vfunc_4C(); // [19] 0x60C308
    virtual void vfunc_50(); // [20] 0
    virtual s32 vfunc_54();  // [21] 0x60C2CC

    /* 0x04 */ u8 unk_04;
    /* 0x05 */ char unk_05[0x7];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ Unk63B3D0* unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

extern "C" void FUN_005d54f0(Unk63B3D0* self, s32 arg1, s32 arg2); // 0x5D54F0

#endif
