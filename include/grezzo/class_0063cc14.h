// The class whose vtable address point is 0x63CC14 (header at 0x63CC0C), a factory with the shape of Unk63AAE8: slot 0
// (0x6122D0) looks a word up in the table at 0x61D834 by its second argument, slot 1 (0x6018B4) constructs, and slot 2
// (0x601AD8) destroys through the object's virtual destructor. No assert string names it.
#ifndef MM3D_CLASS_0063CC14_H
#define MM3D_CLASS_0063CC14_H

#include "global.h"

// What Unk63CC14 makes, the base of a widget's elements: a point (Unk63CF78), a circle (Unk63C844), a rectangle
// (Unk63CF28), a text (Unk63C864) and a picture (Unk63CEB8).
struct Unk63CC14Obj {
    Unk63CC14Obj() : unk_04(0xFFFF), unk_08(NULL) {
    }
    virtual ~Unk63CC14Obj();

    /* 0x4 */ u16 unk_04;
    /* 0x8 */ void* unk_08;
}; // size = 0xC

// What Unk63CC14 makes, by its data's type. Slot 0's table has a size for each.
#define UI_ELEMENT_POINT 0
#define UI_ELEMENT_CIRCLE 1
#define UI_ELEMENT_RECT 2
#define UI_ELEMENT_TEXT 3
#define UI_ELEMENT_PICTURE 4                // one color
#define UI_ELEMENT_PICTURE_4_COLORS 5       // a color for each corner
#define UI_ELEMENT_TEXTURE_PICTURE 6        // a texture and one color
#define UI_ELEMENT_TEXTURE_PICTURE_COLORS 7 // a texture and a color for each corner

// Where a picture finds its texture (FUN_006036b0).
struct Unk6036B0Texture {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u16 unk_4; // 0 when there is none
    /* 0x6 */ char unk_6[0x6];
    /* 0xC */ char texture[1]; // PICTURE_TEXTURE's
};

struct Unk6036B0Source {
    virtual void vfunc_00();
    virtual Unk6036B0Texture* vfunc_04(s32 arg1, u16 index);
};

struct Unk63CC14 {
    virtual u32 vfunc_00(Unk6036B0Source* source, s32 type, const void* data, const void* arg4); // [0] 0x6122D0
    // [1] 0x6018B4: builds the element of a type in memory it is given, from its data; NULL if that is NULL or too
    // small
    virtual void* vfunc_04(void* mem, u32 size, Unk6036B0Source* source, s32 type, const void* data, const void* arg6);
    virtual void vfunc_08(Unk63CC14Obj* obj); // [2] 0x601AD8: obj's virtual destructor
};

#endif
