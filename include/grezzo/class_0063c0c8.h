// The class whose vtable address point is 0x63C0C8 (header at 0x63C0C0). No assert string names it.
// The destructor (slot 0, 0x1332E0) is the key function and is not defined here, so the vtable is
// not emitted. The two methods below are slots 11 and 12; the virtuals between are not declared yet.
#ifndef MM3D_CLASS_0063C0C8_H
#define MM3D_CLASS_0063C0C8_H

#include "global.h"

struct Unk63C0C8 {
    virtual ~Unk63C0C8();
    virtual void vfunc_24(void* arg); // [9] 0x5FD138
    virtual void vfunc_28();          // [10] 0x5EF198
    virtual void vfunc_2C();          // [11] 0x5EF17C
    virtual void vfunc_30();          // [12] 0x5EF160

    /* 0x04 */ f32* unk_04;
    /* 0x08 */ f32* unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ char unk_11[0xF];
    /* 0x20 */ f32 unk_20;
};

struct Unk63C0C8_Four {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

extern "C" {
void FUN_005fcfac(Unk63C0C8* self, void* arg, void* p, u32 n, Unk63C0C8_Four* tmp, u32 flag); // 0x5FCFAC
extern Unk63C0C8_Four D_00621314;
}

#endif
