// The class whose vtable address point is 0x63C168 (header at 0x63C160). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C168_H
#define MM3D_CLASS_0063C168_H

#include "grezzo/class_0063c814.h"

struct Unk63C168 : Unk63C814 {
    Unk63C168();                    // 0x5F2900
    virtual ~Unk63C168();           // [0] 0x5F2940, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F0098
    virtual void vfunc_0C();        // [3] 0x5FD854: a tail call to the base's slot 3
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7); // [5] 0x5F0970
    virtual void vfunc_1C(void* arg); // [7] 0x5F1864
    virtual void vfunc_20();          // [8] 0x5F0A78

    /* 0x170 */ char unk_170[0x4];
    /* 0x174 */ void* widgets[5];
    /* 0x188 */ char unk_188[0x58]; // more widgets, found by vfunc_1C
    /* 0x1E0 */ void* unk_1E0;      // vfunc_1C takes it and the next one from two of the widgets
    /* 0x1E4 */ void* unk_1E4;
    /* 0x1E8 */ char unk_1E8[0xF0];
    /* 0x2D8 */ u8 unk_2D8[5];
};

#endif
