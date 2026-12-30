// The picture element class (vtable address point 0x63CEB8, header at 0x63CEB0; its fields by offset in z3Dlayout.h,
// PICTURE_*). Slot 4 (0x612424) is the rectangle hit test of Unk63CF28 (include/grezzo/class_0063cf28.h), false while
// the byte at +0xC is 0. No assert string names it.
#ifndef MM3D_CLASS_0063CEB8_H
#define MM3D_CLASS_0063CEB8_H

#include "global.h"
#include "grezzo/class_0063cf28.h"
#include "color.h"

// A picture element's data by its type (UI_ELEMENT_*): 6 and 7. The colors are bytes.
struct Unk63CEB8Data6 {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec2f size;
    /* 0x14 */ Vec2f uvPos;
    /* 0x1C */ Vec2f uvSize;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 textureIndex;
    /* 0x28 */ Color_RGBA8 color;
}; // size = 0x2C

struct Unk63CEB8Data7 {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec2f size;
    /* 0x14 */ Vec2f uvPos;
    /* 0x1C */ Vec2f uvSize;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 textureIndex;
    /* 0x28 */ Color_RGBA8 colors[4];
}; // size = 0x38

// What each type's data becomes, which FUN_006036b0 copies to the element's +0x14.
struct Unk63CEB8Picture {
    /* 0x00 */ Vec3f pos; // PICTURE_OFFSET
    /* 0x0C */ Vec2f size;
    /* 0x14 */ Vec2f uvPos;
    /* 0x1C */ Vec2f uvSize;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 textureIndex; // 0xFFFF for none
    /* 0x28 */ Color_RGBAf colors[4];
}; // size = 0x68

struct Unk63CEB8 : Unk63CC14Obj {
    Unk63CEB8() : unk_0C(0) {
    }
    virtual ~Unk63CEB8();    // [0] 0x6038A8, [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x61248C
    // [4] 0x612424: whether (x, y) is inside rect, grown by margin on each side; false while unk_0C is 0
    virtual bool vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin);
    virtual void vfunc_14(); // [5] 0x61235C
    virtual void vfunc_18(); // [6] 0x61241C

    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ bool unk_0D;   // the four corners have one color
    /* 0x0E */ bool unk_0E;   // and each of its channels is 1.0 or more
    /* 0x10 */ void* texture; // PICTURE_TEXTURE
    /* 0x14 */ Unk63CEB8Picture picture;
}; // size = 0x7C

extern "C" {
void FUN_006036b0(Unk63CEB8* self, const Unk63CEB8Picture* picture, Unk6036B0Source* source, s32 arg3); // 0x6036B0
// 0x60379C: works out unk_0D and unk_0E from the picture's colors
void FUN_0060379c(Unk63CEB8* self);
// Set it up from its data, by type.
void FUN_006034d0(Unk63CEB8* self, const void* data, s32 arg2);                                    // 0x6034D0: 4
void FUN_0060360c(Unk63CEB8* self, const void* data, s32 arg2);                                    // 0x60360C: 5
void FUN_00603438(Unk63CEB8* self, const Unk63CEB8Data6* data, Unk6036B0Source* source, s32 arg3); // 0x603438: 6
void FUN_00603574(Unk63CEB8* self, const Unk63CEB8Data7* data, Unk6036B0Source* source, s32 arg3); // 0x603574: 7
void FUN_005c4fac(Color_RGBAf* out, const Color_RGBA8* color);                                     // 0x5C4FAC
}

#endif
