// The class whose vtable address point is 0x63A570 (header at 0x63A568), the file select screen (FileSelectScreen,
// include/z3Dui.h, has its fields). It derives from Unk63A054 and from a second base at +4, and holds the object at
// vtable 0x63CD68 at +0x64. No assert string names it.
#ifndef MM3D_CLASS_0063A570_H
#define MM3D_CLASS_0063A570_H

#include "grezzo/class_0063a708.h"

// The second base (vtable address point 0x63A5BC).
struct Unk63A570Base2 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
};

struct Unk63A570 : Unk63A054, Unk63A570Base2 {
    Unk63A570();             // 0x5BBDD4
    virtual ~Unk63A570();    // [0] 0x5BBE00; [1] (deleting) is 0
    virtual void vfunc_34(); // [13] 0
    virtual void vfunc_38(); // [14] 0
    virtual void vfunc_3C(); // [15] 0
    virtual void vfunc_40(); // [16] 0

    /* 0x008 */ char unk_008[0x5C];
    /* 0x064 */ Unk63CD68 unk_064;
    /* 0x080 */ char unk_080[0x550];
    /* 0x5D0 */ u8 unk_5D0; // slot 11 is done at once while it is 4
};

#endif
