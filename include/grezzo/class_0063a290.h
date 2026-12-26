// The class whose vtable address point is 0x63A290 (header at 0x63A288): the gear screen (GearScreen, include/z3Dui.h,
// has its other fields). No assert string names it. Only the methods its buttons call are declared.
#ifndef MM3D_CLASS_0063A290_H
#define MM3D_CLASS_0063A290_H

#include "grezzo/button_listener.h"

struct Unk63A290 : Unk63A054, UiButtonListener {
    // The touch moves over a button of the screen.
    bool HoldButton(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context);
    // The touch leaves a button of the screen, or ends on it.
    bool ReleaseButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context);

    // The second vtable (0x63A2DC).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x5A5B4C
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x615D4C
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x615DD0

    /* 0x008 */ char unk_008[0x14];
    /* 0x01C */ UiStateLayout* buttons[3];
    /* 0x028 */ char unk_028[0x170];
    /* 0x198 */ u32 held; // the third button's
};

#endif
