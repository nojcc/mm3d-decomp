// The class whose vtable address point is 0x63C4A4 (header at 0x63C49C). No assert string names it.
// It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894) and its
// slot 7 calls that one's slot 7 (0x5FD750).
#ifndef MM3D_CLASS_0063C4A4_H
#define MM3D_CLASS_0063C4A4_H

#include "grezzo/class_0063c814.h"

struct Unk63C4A4 : Unk63C814 {
    Unk63C4A4();                               // 0x5F8438
    virtual ~Unk63C4A4();                      // [0] 0x5F846C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);            // [2] 0x5F82F4
    virtual void vfunc_0C();                   // [3] 0x5F8434
    virtual void vfunc_1C(void* arg);          // [7] 0x5F83A0
    virtual void vfunc_20();                   // [8] 0x5F839C
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F834C

    /* 0x170 */ UiWidget* slots[6];
    /* 0x188 */ UiWidget* detail;
    /* 0x18C */ UiWidget* pictogram;
};

#endif
