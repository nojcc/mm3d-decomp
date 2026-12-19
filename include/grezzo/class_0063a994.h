// The class whose vtable address point is 0x63A994. Slot 0 hands the current window (D_00656010) a 2 through its
// vfunc_28 when asked to. No assert string names it.
#ifndef MM3D_CLASS_0063A994_H
#define MM3D_CLASS_0063A994_H

#include "grezzo/class_0063a0dc.h"

struct Unk63A994Window {
    virtual void vfunc_00() = 0;
    virtual void vfunc_04() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_0C() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_14() = 0;
    virtual void vfunc_18() = 0;
    virtual void vfunc_1C() = 0;
    virtual void vfunc_20() = 0;
    virtual void vfunc_24() = 0;
    virtual void vfunc_28(s32 arg) = 0;
};

struct Unk63A994 {
    bool FUN_006152b4(Unk63A994Window* window, s32 flag); // [0] 0x6152B4
};

#endif
