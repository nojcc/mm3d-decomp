// The class whose vtable address point is 0x63BA68 (header at 0x63BA60): slot 0 is 0x5E1AF0, slot 5 0x5E1B04 and slot
// 12 0x5E25D4; the others are 0 (--vfe). Slot 0 is not a destructor, and it is the key function. No assert string
// names it.
#ifndef MM3D_CLASS_0063BA68_H
#define MM3D_CLASS_0063BA68_H

#include "global.h"

struct Unk63BA68 {
    virtual void vfunc_00(); // [0] 0x5E1AF0: clears unk_08 if it is set
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0
    virtual void vfunc_10(); // [4] 0
    virtual void vfunc_14(); // [5] 0x5E1B04: 1520 bytes, not read yet
    virtual void vfunc_18(); // [6] 0
    virtual void vfunc_1C(); // [7] 0
    virtual void vfunc_20(); // [8] 0
    virtual void vfunc_24(); // [9] 0
    virtual void vfunc_28(); // [10] 0
    virtual void vfunc_2C(); // [11] 0
    virtual void vfunc_30(); // [12] 0x5E25D4: clears unk_04

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
};

#endif
