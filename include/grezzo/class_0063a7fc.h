// The Items screens' base (vtable address point 0x63A7FC, header at 0x63A7F4) as a class deriving from Unk63A0DC. Its
// other slots are written as C functions on ItemScreen (include/z3Dui.h); slot 8 calls the base's Update, a member,
// so it is written here. No assert string names it.
#ifndef MM3D_CLASS_0063A7FC_H
#define MM3D_CLASS_0063A7FC_H

#include "grezzo/class_0063a0dc.h"

// Its second base (vtable address point 0x63A898), at +0x20.
struct Unk63A7FCBase2 {
    virtual void vfunc_00(); // [0] 0x5C0388
};

struct Unk63A7FC : Unk63A0DC, Unk63A7FCBase2 {
    Unk63A7FC();                           // 0x5C2A00
    virtual ~Unk63A7FC();                  // [0] 0x5C2A40
    void Update(UiScreenContext* context); // [8] 0x5A1BC8: the base's (a tail call armlink made a NOP)
    // [22] to [36]: ItemScreenVtable's slots of the same numbers (include/z3Dui.h)
    virtual void vfunc_58();
    virtual void vfunc_5C();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68();
    virtual void vfunc_6C();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7C();
    virtual void vfunc_80();
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8C();
    virtual void vfunc_90();

    /* 0x24 */ char unk_24[0x7A];
    /* 0x9E */ u8 unk_9E;
    /* 0x9F */ u8 unk_9F;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x2];
    /* 0xA3 */ u8 unk_A3; // 0xFF to start with
    /* 0xA4 */ char unk_A4[0x2];
    /* 0xA6 */ u8 unk_A6;
};

#endif
