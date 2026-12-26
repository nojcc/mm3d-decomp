// The class whose vtable address point is 0x63CF48 (header at 0x63CF40). No assert string names it.
// It derives from the class at 0x63C814 and keeps all its slots but 7.
#ifndef MM3D_CLASS_0063CF48_H
#define MM3D_CLASS_0063CF48_H

#include "grezzo/class_0063c814.h"

struct Unk63CF48 : Unk63C814 {
    virtual ~Unk63CF48();             // [0] 0x603C14, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(void* arg); // [7] 0x603BC8
};

#endif
