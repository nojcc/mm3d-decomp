// The class whose vtable address point is 0x63C258 (header at 0x63C250). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C258_H
#define MM3D_CLASS_0063C258_H

#include "grezzo/class_0063c814.h"

struct Unk63C258 : Unk63C814 {
    virtual ~Unk63C258();           // [0] 0x5F3CA8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F34B4
    virtual void vfunc_0C();        // [3] 0x5F3C8C
    virtual void vfunc_1C();        // [7] 0x5F38C0
    virtual void vfunc_20();        // [8] 0x5F37D4
};

#endif
