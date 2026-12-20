// The class whose vtable address point is 0x63CF28 (header at 0x63CF20): slot 0 is 0x603B9C, slot 3 0x612690, slot 4
// (0x612634) a hit test of a point against a rectangle, slot 5 0x612580. No assert string names it.
#ifndef MM3D_CLASS_0063CF28_H
#define MM3D_CLASS_0063CF28_H

#include "global.h"

struct Unk63CF28Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct Unk63CF28 {
    virtual void vfunc_00(); // [0] 0x603B9C
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x612690
    // [4] 0x612634: whether (x, y) is inside rect, grown by margin on each side
    virtual bool vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin);
};

#endif
