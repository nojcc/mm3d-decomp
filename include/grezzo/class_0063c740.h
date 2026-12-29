// The class whose vtable address point is 0x63C740 (header at 0x63C738). No assert string names it.
// It derives from the class at 0x63C814: slots 5, 6 and 9 are that one's.
#ifndef MM3D_CLASS_0063C740_H
#define MM3D_CLASS_0063C740_H

#include "grezzo/class_0063c814.h"

// What UiWidget's constructor builds one of too.
struct Unk5C4E14 {
    Unk5C4E14(); // 0x5C4E14

    /* 0x00 */ Vec3f a;
    /* 0x0C */ Vec3f b;
    /* 0x18 */ Vec3f c;
    /* 0x24 */ Vec2f d;
    /* 0x2C */ Vec2f e;
    /* 0x34 */ f32 f;
    /* 0x38 */ f32 g[4];
    /* 0x48 */ u32 h;
    /* 0x4C */ u32 i;
}; // size = 0x50

struct Unk5FB598 {
    Unk5FB598(); // 0x5FB598

    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk5C4E14 unk_08;
};

struct Unk1F202C {
    Unk1F202C();  // 0x1F202C
    ~Unk1F202C(); // one instruction: the linker removed every call

    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ char unk_8[0x24];
}; // size = 0x2C

struct Unk63C740 : Unk63C814 {
    Unk63C740();                      // 0x5FBE84
    virtual ~Unk63C740();             // [0] 0x5FBED0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5FB320
    virtual void vfunc_0C();          // [3] 0x5EAEB0
    virtual void vfunc_10();          // [4] 0x161AB4
    virtual void vfunc_1C(void* arg); // [7] 0x5FB66C
    virtual void vfunc_20();          // [8] 0x5FB5AC

    /* 0x170 */ Unk5FB598 unk_170[8];
    /* 0x430 */ char unk_430[0x44];
    /* 0x474 */ Unk5C4E14 unk_474;
    /* 0x4C4 */ Unk5C4E14 unk_4C4;
    /* 0x514 */ char unk_514[0x4];
    /* 0x518 */ Unk1F202C unk_518;
};

extern "C" {
Unk1F202C* FUN_005fb564(Unk63C740* self); // 0x5FB564: unk_518
}

#endif
