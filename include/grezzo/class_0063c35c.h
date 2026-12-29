// The class whose vtable address point is 0x63C35C (header at 0x63C354). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C35C_H
#define MM3D_CLASS_0063C35C_H

#include "grezzo/class_0063c814.h"

struct Unk63C35C : Unk63C814 {
    Unk63C35C();                      // 0x5F5748
    virtual ~Unk63C35C();             // [0] 0x5F5774, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F56BC
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F56EC

    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x174 */ UiAnimPlayer* player;
    /* 0x178 */ UiAnim* anim;
};

#endif
