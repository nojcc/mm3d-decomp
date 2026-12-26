// The class whose vtable address point is 0x63C6D8 (header at 0x63C6D0). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C6D8_H
#define MM3D_CLASS_0063C6D8_H

#include "grezzo/class_0063c814.h"

struct Unk63C6D8 : Unk63C814 {
    virtual ~Unk63C6D8();             // [0] 0x5FB210, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5FA548
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5FB0A8
    virtual void vfunc_28();          // [10] 0x5FA568

    /* 0x170 */ char unk_170[0x20];
    /* 0x190 */ u16 unk_190;
    /* 0x192 */ u8 unk_192;
    /* 0x194 */ void* icon;
    /* 0x198 */ void* iconLayout;
};

#endif
