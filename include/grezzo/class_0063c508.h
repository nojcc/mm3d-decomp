// The class whose vtable address point is 0x63C508 (header at 0x63C500). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C508_H
#define MM3D_CLASS_0063C508_H

#include "grezzo/class_0063c814.h"

struct Unk63C508 : Unk63C814 {
    Unk63C508();                      // 0x5F874C
    virtual ~Unk63C508();             // [0] 0x5F8764, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F86CC
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5FD74C
};

#endif
