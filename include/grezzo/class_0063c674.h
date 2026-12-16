// The class whose vtable address point is 0x63C674 (header at 0x63C66C). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C674_H
#define MM3D_CLASS_0063C674_H

#include "grezzo/class_0063c814.h"

struct Unk63C674 : Unk63C814 {
    virtual ~Unk63C674();           // [0] 0x5F9E50, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F9CB8
    virtual void vfunc_0C();        // [3] 0: --vfe removed it
    virtual void vfunc_1C();        // [7] 0x5F9CD8
};

#endif
