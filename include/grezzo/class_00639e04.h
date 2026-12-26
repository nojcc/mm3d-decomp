// The class whose vtable address point is 0x639E04 (header at 0x639DFC), a screen part with four buttons. No assert
// string names it. Only the methods its buttons call are declared.
#ifndef MM3D_CLASS_00639E04_H
#define MM3D_CLASS_00639E04_H

#include "grezzo/button_listener.h"

struct Unk639E04 : Unk63A054, UiButtonListener {
    // The second vtable (0x639E50).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x615728
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6155D8
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x61563C

    /* 0x08 */ char unk_08[0x10];
    /* 0x18 */ UiLayout* unk_18; // its four buttons are at +0x2B0
};

#endif
