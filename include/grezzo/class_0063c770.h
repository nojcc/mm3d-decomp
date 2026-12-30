// The class whose vtable address point is 0x63C770 (header at 0x63C768). No assert string names it.
// It derives from the class at 0x63C814, and is the only one of them that replaces slot 4 (0x161AB4).
#ifndef MM3D_CLASS_0063C770_H
#define MM3D_CLASS_0063C770_H

#include "grezzo/class_0063c814.h"

struct Unk63C770 : Unk63C814 {
    Unk63C770();                    // 0x5FCDD4
    virtual ~Unk63C770();           // [0] 0x5FCE18, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5FBF00
    virtual void vfunc_0C();        // [3] 0: --vfe removed it
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, s32 extra); // [4] 0x5FCCD0
    virtual void vfunc_1C(void* arg);                                       // [7] 0x5FC0B4
    virtual void vfunc_20();                                                // [8] 0x5FBF78

    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173;
    /* 0x174 */ u8 unk_174;
    /* 0x175 */ u8 unk_175;
    /* 0x176 */ u8 unk_176; // the frame FUN_005fbfcc gives the seal's icon
    /* 0x177 */ char unk_177[0x389];
    /* 0x500 */ void* unk_500;
    /* 0x504 */ UiWidget* widget;
    /* 0x508 */ UiLayout* layout;
};

#endif
