// The class whose vtable address point is 0x63C4D8 (header at 0x63C4D0). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C4D8_H
#define MM3D_CLASS_0063C4D8_H

#include "grezzo/class_0063c814.h"

struct Unk63C4D8 : Unk63C814 {
    Unk63C4D8();                      // 0x5F868C
    virtual ~Unk63C4D8();             // [0] 0x5F86C8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F8494
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F8588

    /* 0x170 */ u8 unk_170;
    /* 0x171 */ char unk_171[0x3];
    /* 0x174 */ UiWidget* bar;
    /* 0x178 */ UiAnimPlayer* player;
    /* 0x17C */ Vec3f unk_17C; // the gauge's height, the value it shows and its most
};

extern "C" {
// Show a new value (and most), if it differs.
void FUN_005f84b4(Unk63C4D8* self, f32 value);          // 0x5F84B4
void FUN_005f8660(Unk63C4D8* self, f32 value, f32 max); // 0x5F8660
}

#endif
