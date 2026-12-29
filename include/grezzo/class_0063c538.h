// The class whose vtable address point is 0x63C538 (header at 0x63C530). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C538_H
#define MM3D_CLASS_0063C538_H

#include "grezzo/class_0063c814.h"

struct Unk63C538 : Unk63C814 {
    Unk63C538();                      // 0x5F87F0
    virtual ~Unk63C538();             // [0] 0x5F8810, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F8768
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F8788

    /* 0x170 */ UiAnimPlayer* player; // vfunc_1C's "main"
};

#endif
