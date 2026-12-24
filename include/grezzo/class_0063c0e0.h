// The class whose vtable address point is 0x63C0E0 (header at 0x63C0D8): a button with a second rectangle over it that
// fades in and out. The save screen (0x14222C) makes them. No assert string names it. Slots 0 and 1 (the destructors)
// are 0 in the vtable: --vfe removed them. The key function is not defined here, so the vtable is not emitted.
#ifndef MM3D_CLASS_0063C0E0_H
#define MM3D_CLASS_0063C0E0_H

#include "global.h"

// A rectangle of a texture to draw.
struct Unk63C0E0Rect {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y; // slot 2 (0x5FD1A0) moves it by 2 while the button is pressed
    /* 0x08 */ f32 width;
    /* 0x0C */ f32 height;
    /* 0x10 */ char unk_10[0x1C]; // the part of the texture, an offset and a scale (FUN_005fcfac)
    /* 0x2C */ Color_RGBAf color; // slot 2 darkens it to 0.7 while the button is pressed
};

struct Unk63C0E0 {
    virtual ~Unk63C0E0();
    virtual void vfunc_08(void* touch); // [2] 0x5FD1A0: steps the button by the touch
    virtual void vfunc_0C(void* arg);   // [3] 0x5FD138: draws both rectangles
    virtual void vfunc_10();            // [4] 0x5EF198: fades the second rectangle in and out
    virtual void vfunc_14();            // [5] 0x5EF17C
    virtual void vfunc_18();            // [6] 0x5EF160

    /* 0x04 */ Unk63C0E0Rect* unk_04;
    /* 0x08 */ Unk63C0E0Rect* unk_08;
    /* 0x0C */ void* texture; // FUN_005fcfac divides by its size, at +0x30 and +0x32
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ char unk_11[0x3];
    /* 0x14 */ s32 state; // slot 2's, 0 to 4
    /* 0x18 */ s32 timer; // frames slot 2 waits in a state
    /* 0x1C */ u8 unk_1C; // slot 2 sets it when the touch is let go on the button
    /* 0x1D */ char unk_1D[0x3];
    /* 0x20 */ f32 unk_20; // what slot 4 adds to the second rectangle's alpha
};

struct Unk63C0E0_Four {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

extern "C" {
void FUN_005fcfac(Unk63C0E0* self, void* arg, Unk63C0E0Rect* rect, void* texture, Unk63C0E0_Four* tmp,
                  u32 flag); // 0x5FCFAC
extern Unk63C0E0_Four D_00621314;
}

#endif
