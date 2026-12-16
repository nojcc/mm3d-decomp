// The class whose vtable address point is 0x63C328 (header at 0x63C320). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C328_H
#define MM3D_CLASS_0063C328_H

#include "grezzo/class_0063c814.h"

struct Unk63C328 : Unk63C814 {
    virtual ~Unk63C328();               // [0] 0x5F5694, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);     // [2] 0x5F507C
    virtual void vfunc_0C();            // [3] 0x5F5678
    virtual void vfunc_14();            // [5] 0x5F5108
    virtual void vfunc_1C();            // [7] 0x5F53A4
    virtual void vfunc_20();            // [8] 0x5F51E4
    virtual void FUN_005f50d4(s32 arg); // [10] 0x5F50D4

    /* 0x170 */ char unk_170[0x1C];
    /* 0x18C */ void* widget;
};

#endif
