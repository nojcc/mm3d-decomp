// The class whose vtable address point is 0x63C2B8 (header at 0x63C2B0). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894)
// and its slot 7 calls that one's slot 7 (0x5FD750) first.
#ifndef MM3D_CLASS_0063C2B8_H
#define MM3D_CLASS_0063C2B8_H

#include "grezzo/class_0063c814.h"

struct Unk63C2B8 : Unk63C814 {
    Unk63C2B8();                               // 0x5F3EE4
    virtual ~Unk63C2B8();                      // [0] 0x5F3F04, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);            // [2] 0x5F3DFC
    virtual void vfunc_0C();                   // [3] 0x5F3EE0
    virtual void vfunc_1C(void* arg);          // [7] 0x5F3E8C
    virtual void vfunc_20();                   // [8] 0x5F3E88
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F3E54
    virtual void vfunc_2C();                   // [11] 0: --vfe removed it

    /* 0x170 */ UiWidget* slots[2];
    /* 0x178 */ u8 unk_178;
};

#endif
