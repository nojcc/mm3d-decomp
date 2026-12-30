// The class whose vtable address point is 0x63CCAC (header at 0x63CCA4). No assert string names it.
// It derives from the class at 0x63C814, and replaces its slot 6 rather than slot 7.
#ifndef MM3D_CLASS_0063CCAC_H
#define MM3D_CLASS_0063CCAC_H

#include "grezzo/class_0063c814.h"

struct Unk63CCAC : Unk63C814 {
    Unk63CCAC();                    // 0x6024D8
    virtual ~Unk63CCAC();           // [0] 0x60252C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x6023C8
    virtual void vfunc_0C();        // [3] 0: --vfe removed it
    virtual void vfunc_18();        // [6] 0x602428

    /* 0x170 */ UiWidget* widgets[14];       // vfunc_18 finds them by D_006564A0's names
    /* 0x1A8 */ struct Unk63AC50* panes[14]; // FUN_005c58a8's finds for the same names
};

#endif
