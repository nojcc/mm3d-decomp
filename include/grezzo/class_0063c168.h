// The class whose vtable address point is 0x63C168 (header at 0x63C160). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C168_H
#define MM3D_CLASS_0063C168_H

#include "grezzo/class_0063c814.h"

struct Unk63C168 : Unk63C814 {
    virtual ~Unk63C168();           // [0] 0x5F2940, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F0098
    virtual void vfunc_0C();        // [3] 0x5FD854 (a pad row: a tail call to the base's slot 3)
    virtual void vfunc_14();        // [5] 0x5F0970
    virtual void vfunc_1C();        // [7] 0x5F1864
    virtual void vfunc_20();        // [8] 0x5F0A78
};

#endif
