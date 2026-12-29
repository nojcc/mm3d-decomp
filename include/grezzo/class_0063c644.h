// The class whose vtable address point is 0x63C644 (header at 0x63C63C). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C644_H
#define MM3D_CLASS_0063C644_H

#include "grezzo/class_0063c814.h"

struct Unk63C644 : Unk63C814 {
    Unk63C644();                      // 0x5F9C90
    virtual ~Unk63C644();             // [0] 0x5F9CB4, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F9BB4
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F9C0C

    /* 0x170 */ u8 ready; // set by vfunc_1C
    /* 0x174 */ UiAnimPlayer* player;
};

#endif
