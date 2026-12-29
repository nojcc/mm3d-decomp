// The class whose vtable address point is 0x63C38C (header at 0x63C384). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C38C_H
#define MM3D_CLASS_0063C38C_H

#include "grezzo/class_0063c814.h"

struct Unk63C38C : Unk63C814 {
    Unk63C38C();                      // 0x5F5850
    virtual ~Unk63C38C();             // [0] 0x5F587C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F5778
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F57C4

    /* 0x170 */ UiAnim* anims[3];
    /* 0x17C */ UiAnimPlayer* player;
    /* 0x180 */ s32 unk_180;
};

extern "C" {
void FUN_005f5798(Unk63C38C* self); // 0x5F5798: plays anims[0] and clears unk_180
}

#endif
