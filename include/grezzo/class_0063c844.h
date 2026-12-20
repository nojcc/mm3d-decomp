// The class whose vtable address point is 0x63C844 (header at 0x63C83C): slot 0 is 0x5FD898, slot 3 0x611EB8, slot 4
// (0x611E78) a hit test of a point against a circle, slot 5 0x611E0C. No assert string names it.
#ifndef MM3D_CLASS_0063C844_H
#define MM3D_CLASS_0063C844_H

#include "global.h"

struct Unk63C844Circle {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 radius;
};

struct Unk63C844 {
    virtual void vfunc_00(); // [0] 0x5FD898
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x611EB8
    // [4] 0x611E78: whether (x, y) is inside circle, its radius grown by 1 when grow is set
    virtual bool vfunc_10(f32 x, f32 y, const Unk63C844Circle* circle, bool grow);
};

#endif
