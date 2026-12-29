// The class whose vtable address point is 0x63CD78 (header at 0x63CD70). No assert string names it.
// It derives from the class at 0x63CAA0 and keeps that one's slot 5.
#ifndef MM3D_CLASS_0063CD78_H
#define MM3D_CLASS_0063CD78_H

#include "grezzo/class_0063caa0.h"

struct Unk63CD78 : Unk63CAA0 {
    Unk63CD78();                      // 0x603200
    virtual ~Unk63CD78();             // [0] 0x603220, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x603064
    virtual void vfunc_1C(void* arg); // [7] 0x6030BC
    virtual void vfunc_28(s32 index); // [10] 0x6031B0
    virtual void vfunc_2C();          // [11] to [14] 0: --vfe removed them
    virtual void vfunc_30();          //
    virtual void vfunc_34();          //
    virtual void vfunc_38();          //

    /* 0x1C0 */ UiAnimPlayer* player;
    /* 0x1C4 */ UiAnim* anims[4];
}; // size = 0x1D4

#endif
