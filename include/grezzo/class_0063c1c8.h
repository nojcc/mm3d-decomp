// The class whose vtable address point is 0x63C1C8 (header at 0x63C1C0). No assert string names it.
// It derives from the class at 0x63C814. The file select's three plates (Unk63A570) are its objects.
#ifndef MM3D_CLASS_0063C1C8_H
#define MM3D_CLASS_0063C1C8_H

#include "grezzo/class_0063c814.h"

struct Unk63C1C8 : Unk63C814 {
    Unk63C1C8();                      // 0x5F31E8
    virtual ~Unk63C1C8();             // [0] 0x5F3200, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F3118
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F3160

    /* 0x170 */ UiStateLayout* button;
    /* 0x174 */ void* unk_174;
    /* 0x178 */ void* unk_178;
};

#endif
