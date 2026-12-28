// The class whose vtable address point is 0x63CAA0 (header at 0x63CA98). No assert string names it.
// It derives from the class at 0x63C814 and is the base of the classes at 0x63CD78 and 0x63CDBC: they keep its
// slot 5 (0x600C98) and their slot 2 calls its slot 2 (0x600BEC). Its destructor (0x6011F8) is inline, since
// theirs reach 0x5FD894 directly, so its vtable comes with its first virtual defined out of line, slot 2, which
// no file defines yet.
#ifndef MM3D_CLASS_0063CAA0_H
#define MM3D_CLASS_0063CAA0_H

#include "grezzo/class_0063c814.h"
#include "z3Dlayout.h"

struct Unk63CAA0 : Unk63C814 {
    Unk63CAA0();           // 0x6011A0
    virtual ~Unk63CAA0() { // [0] 0x6011F8, [1] 0 (--vfe removed the deleting one)
    } //
    virtual void vfunc_08(Vec3f v); // [2] 0x600BEC
    virtual void vfunc_0C();        // [3] 0: --vfe removed it
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7); // [5] 0x600C98
    virtual void vfunc_1C(void* arg); // [7] 0x60103C
    virtual void vfunc_28(s32 index); // [10] 0x601114

    bool FUN_00600c78(u8 index, const char* name);      // 0x600C78
    UiWidget* FUN_006121dc(u8 index, const char* name); // 0x6121DC: searches pane index for name
    bool FUN_0060101c(u8 index, const char* name);      // 0x60101C
    UiWidget* FUN_00601010(u8 index);                   // 0x601010: what FUN_0060101c found

    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ struct UiButtonListener* unk_184; // the screen's listener, or 0; 0x600C98 calls it
    /* 0x188 */ u8 unk_188;
    /* 0x189 */ char unk_189[0x3];
    /* 0x18C */ u8 current; // vfunc_28's index
    /* 0x18D */ u8 enabled; // vfunc_28 does nothing while 0
    /* 0x190 */ UiWidget* panes[4];
    /* 0x1A0 */ UiWidget* unk_1A0[4]; // FUN_00600c78's finds, under panes
    /* 0x1B0 */ UiWidget* unk_1B0[4]; // FUN_0060101c's
}; // size = 0x1C0

extern "C" {
// Searches widget and its children, last first, for name; recursive.
UiWidget* FUN_006121e8(void* self, UiWidget* widget, const char* name); // 0x6121E8
}

#endif
