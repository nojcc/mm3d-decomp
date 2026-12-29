// The class whose vtable address point is 0x63C568 (header at 0x63C560). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C568_H
#define MM3D_CLASS_0063C568_H

#include "grezzo/class_0063c814.h"

struct Unk63C568 : Unk63C814 {
    Unk63C568();                      // 0x5F88B8
    virtual ~Unk63C568();             // [0] 0x5F88E8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F8814
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F8834

    /* 0x170 */ UiAnim* anims[4];
    /* 0x180 */ UiAnimPlayer* player;
};

#endif
