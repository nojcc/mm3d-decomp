// The class whose vtable address point is 0x63C420 (header at 0x63C418): slot 2 is Unk63C814's (0x5FD538), so it
// shares that class's base; slot 8 (0x5F71C8) clears its 14 entries at +0x17C and the fields after them. No assert
// string names it.
#ifndef MM3D_CLASS_0063C420_H
#define MM3D_CLASS_0063C420_H

#include "global.h"
#include "grezzo/class_0063c814.h"

// One of the 14 entries slot 8 clears, 0x30 bytes.
struct Unk63C420Entry {
    /* 0x00 */ Unk63C814* layout; // the button
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ UiWidget* unk_14; // touched instead of a button without a song
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x4];
}; // size = 0x30

struct Unk63C420;

extern "C" {
void FUN_005f6c9c(Unk63C420* self, s32 index, bool sound); // 0x5F6C9C: moves the cursor to a button
// 0x5F78B4: steps the buttons; whether none was touched, or arg3
bool FUN_005f78b4(Unk63C420* self, bool pressed, bool held, bool arg3, f32 step, f32 x, f32 y);
}

struct Unk63C420 {
    virtual void vfunc_00(); // [0] 0x5F7D38
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0x5FD538 (Unk63C814_vfunc_08)
    virtual void vfunc_0C(); // [3] 0x5FD858
    virtual void vfunc_10(); // [4] 0x5F7A3C
    virtual void vfunc_14(); // [5] 0x5FD558
    virtual void vfunc_18(); // [6] 0x5FD594
    virtual void vfunc_1C(); // [7] 0x5F76F8
    virtual void vfunc_20(); // [8] 0x5F71C8: clears the entries and the fields after them

    /* 0x004 */ char unk_004[0x174];
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x2];
    /* 0x17C */ Unk63C420Entry entries[14];
    /* 0x41C */ s32 unk_41C;
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ s32 unk_424;
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ u8 unk_438;
    /* 0x43C */ s32 unk_43C;
};

#endif
