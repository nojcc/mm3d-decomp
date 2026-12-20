// The picture element class (vtable address point 0x63CEB8, header at 0x63CEB0; its fields by offset in z3Dlayout.h,
// PICTURE_*). Slot 4 (0x612424) is the rectangle hit test of Unk63CF28 (include/grezzo/class_0063cf28.h), false while
// the byte at +0xC is 0. No assert string names it.
#ifndef MM3D_CLASS_0063CEB8_H
#define MM3D_CLASS_0063CEB8_H

#include "global.h"
#include "grezzo/class_0063cf28.h"

struct Unk63CEB8 {
    virtual void vfunc_00(); // [0] 0x6038A8
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x61248C
    // [4] 0x612424: whether (x, y) is inside rect, grown by margin on each side; false while unk_0C is 0
    virtual bool vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin);
    virtual void vfunc_14(); // [5] 0x61235C
    virtual void vfunc_18(); // [6] 0x61241C

    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ u8 unk_0C;
};

#endif
