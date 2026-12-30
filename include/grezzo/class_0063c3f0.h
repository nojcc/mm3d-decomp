// The class whose vtable address point is 0x63C3F0 (header at 0x63C3E8). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C3F0_H
#define MM3D_CLASS_0063C3F0_H

#include "grezzo/class_0063c814.h"

struct Unk63C3F0 : Unk63C814 {
    Unk63C3F0();                      // 0x5F6C80
    virtual ~Unk63C3F0();             // [0] 0x5F6C98, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F6BF8
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F6C18

    /* 0x170 */ UiAnimPlayer* player;
    /* 0x174 */ UiAnim* anims[5];
};

#endif
