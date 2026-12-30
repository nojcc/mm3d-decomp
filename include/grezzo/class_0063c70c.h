// The class whose vtable address point is 0x63C70C (header at 0x63C704). No assert string names it.
// It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894) and its
// slot 7 calls that one's slot 7 (0x5FD750) first.
#ifndef MM3D_CLASS_0063C70C_H
#define MM3D_CLASS_0063C70C_H

#include "grezzo/class_0063c814.h"

struct Unk63C70C : Unk63C814 {
    Unk63C70C();                      // 0x5FB2E0
    virtual ~Unk63C70C();             // [0] 0x5FB2F8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5FB214
    virtual void vfunc_0C();          // [3] 0x5FB2DC
    virtual void vfunc_1C(void* arg); // [7] 0x5FB2A4
    virtual void vfunc_20();          // [8] 0x5FB2A0
    virtual void vfunc_28(s32 arg);   // [10] 0x5FB26C

    /* 0x170 */ UiWidget* textPane;
};

#endif
