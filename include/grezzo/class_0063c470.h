// The class whose vtable address point is 0x63C470 (header at 0x63C468). No assert string names it.
// It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C470_H
#define MM3D_CLASS_0063C470_H

#include "grezzo/class_0063c814.h"

struct Unk63C470 : Unk63C814 {
    virtual ~Unk63C470();           // [0] 0x5F82CC, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F7D3C
    virtual void vfunc_0C();        // [3] 0x5F82B0
    virtual void vfunc_14();        // [5] 0x5F7DD8
    virtual void vfunc_1C();        // [7] 0x5F80A0
    virtual void vfunc_20();        // [8] 0x5F7E80
    virtual void vfunc_28(s32 arg); // [10] 0x5F7D94

    /* 0x170 */ char unk_170[0xB0];
    /* 0x220 */ void* widget;
};

#endif
