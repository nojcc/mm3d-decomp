// The class whose vtable address point is 0x63C1F8 (header at 0x63C1F0). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C1F8_H
#define MM3D_CLASS_0063C1F8_H

#include "grezzo/class_0063c814.h"

struct Unk63C1F8 : Unk63C814 {
    virtual ~Unk63C1F8();           // [0] 0x5F3328, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F3204
    virtual void vfunc_0C();        // [3] 0x5F330C
    virtual void vfunc_1C();        // [7] 0x5F32B8
    virtual void vfunc_20();        // [8] 0x5F32B4
};

#endif
