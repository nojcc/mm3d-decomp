// The class whose vtable address point is 0x639E64 (header at 0x639E5C): the main screen (MainScreen,
// include/z3Dlayout.h, has its other fields). No assert string names it. Only the methods its buttons call are
// declared.
#ifndef MM3D_CLASS_00639E64_H
#define MM3D_CLASS_00639E64_H

#include "grezzo/button_listener.h"

struct Unk639E64 : Unk63A054, UiButtonListener {
    virtual ~Unk639E64(); // [0] 0x59C038

    // The touch starts on a button of the screen.
    bool PressButton(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);

    // The second vtable (0x639EB0).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x6158AC
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6157AC
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x615894

    /* 0x08 */ char unk_08[0x3C];
    /* 0x44 */ UiStateLayout* unk_44;
    /* 0x48 */ UiStateLayout* unk_48;
    /* 0x4C */ UiStateLayout* unk_4C;
    /* 0x50 */ UiStateLayout* unk_50;
    /* 0x54 */ char unk_54[0xC];
    /* 0x60 */ UiStateLayout* unk_60;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ UiStateLayout* unk_68;
    /* 0x6C */ ItemIcon* unk_6C;
    /* 0x70 */ ItemIcon* unk_70;
    /* 0x74 */ ItemIcon* unk_74;
    /* 0x78 */ ItemIcon* unk_78;
    /* 0x7C */ ItemIcon* unk_7C;
    /* 0x80 */ char unk_80[0x38];
    /* 0xB8 */ UiAnimPlayer* unk_B8;
};

extern "C" {
void FUN_0059b2ec(Unk639E64* self, UiStateLayout* button, s32 arg2); // 0x59B2EC
bool FUN_0059a548(Unk639E64* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x59A548
}

#endif
