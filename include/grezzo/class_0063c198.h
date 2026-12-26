// The class whose vtable address point is 0x63C198 (header at 0x63C190). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C198_H
#define MM3D_CLASS_0063C198_H

#include "grezzo/class_0063c814.h"

struct Unk63C198 : Unk63C814 {
    virtual ~Unk63C198();             // [0] 0x5F3114, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F2968
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F2D4C
};

#endif
