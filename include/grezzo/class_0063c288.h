// The class whose vtable address point is 0x63C288 (header at 0x63C280). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C288_H
#define MM3D_CLASS_0063C288_H

#include "grezzo/class_0063c814.h"

struct Unk63C288 : Unk63C814 {
    Unk63C288();                      // 0x5F3DD0
    virtual ~Unk63C288();             // [0] 0x5F3DF8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F3CB8
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F3CE8

    /* 0x170 */ u8 ready; // set by vfunc_1C
    /* 0x174 */ void* players[2];
    /* 0x17C */ void* unk_17C[3]; // set by vfunc_1C
};

#endif
