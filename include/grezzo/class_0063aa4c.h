// The class whose vtable address point is 0x63AA4C (header at 0x63AA44; [0] 0x5C3E14, [1] 0x150DEC), 0x68 bytes, with
// four Unk63AAD8 (vtable 0x63AAD8, header at 0x63AAD0, both slots 0) inside it. The UI code at 0x12CB44, 0x13BB0C and
// 0x13BEC4 constructs one. No assert string names either class.
#ifndef MM3D_CLASS_0063AA4C_H
#define MM3D_CLASS_0063AA4C_H

#include "global.h"

struct Unk63AAD8 {
    Unk63AAD8() : unk_04(0), unk_08(0), unk_0C(0), unk_10(0) {
    }
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_04(); // [1] 0

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
}; // size = 0x14

struct Unk63AA4C {
    Unk63AA4C();             // 0x150D60
    virtual void vfunc_00(); // [0] 0x5C3E14
    virtual ~Unk63AA4C();    // [1] 0x150DEC; [2] (deleting) is 0
    // 0x150AC0: walks the data, handing what it finds to the listener; false when it could not
    s32 FUN_00150ac0(const void* data, u32 size, void* listener);

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ Unk63AAD8 unk_14;
    /* 0x28 */ Unk63AAD8 unk_28;
    /* 0x3C */ Unk63AAD8 unk_3C;
    /* 0x50 */ Unk63AAD8 unk_50;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65;
    /* 0x66 */ u8 unk_66;
    /* 0x67 */ u8 unk_67;
}; // size = 0x68

#endif
