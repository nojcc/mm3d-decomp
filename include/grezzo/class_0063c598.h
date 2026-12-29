// The class whose vtable address point is 0x63C598 (header at 0x63C590). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C598_H
#define MM3D_CLASS_0063C598_H

#include "grezzo/class_0063c814.h"

struct Unk63C598 : Unk63C814 {
    Unk63C598();                      // 0x5F8ACC
    virtual ~Unk63C598();             // [0] 0x5F8AEC, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F88EC
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F899C

    /* 0x170 */ u8 ready; // set by vfunc_1C, cleared by vfunc_08
    /* 0x174 */ UiAnimPlayer* players[7];
    /* 0x190 */ UiWidget* iconComp;
    /* 0x194 */ UiWidget* tenHour;
    /* 0x198 */ UiAnimPlayer* inOutPlayer;
    /* 0x19C */ UiAnim* inOutAnims[2];
};

#endif
