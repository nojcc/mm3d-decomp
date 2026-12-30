// The class whose vtable address point is 0x63CDBC (header at 0x63CDB4). No assert string names it.
// It derives from the class at 0x63CAA0 and keeps that one's slot 5.
#ifndef MM3D_CLASS_0063CDBC_H
#define MM3D_CLASS_0063CDBC_H

#include "grezzo/class_0063caa0.h"
#include "grezzo/class_0063cc30.h"

struct Unk63CDBC : Unk63CAA0 {
    Unk63CDBC();                      // 0x603348
    virtual ~Unk63CDBC();             // [0] 0x603360, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x603224
    virtual void vfunc_1C(void* arg); // [7] 0x603244
    virtual void vfunc_28(s32 index); // [10] 0x6032E8
    virtual void vfunc_2C(s32 index); // [11] 0x603308

    /* 0x1C0 */ Unk63CC30* icons;
}; // size = 0x1C4

#endif
