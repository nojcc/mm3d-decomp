// The class whose vtable address point is 0x63A3DC (header at 0x63A3D4): the Bombers' Notebook's screen
// (ScheduleScreen, include/z3Dschedule.h, has its other fields). No assert string names it. Only the methods its
// buttons call are declared.
#ifndef MM3D_CLASS_0063A3DC_H
#define MM3D_CLASS_0063A3DC_H

#include "grezzo/button_listener.h"

struct Unk63A3DC : Unk63A054, UiButtonListener {
    // The second vtable (0x63A428).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x6163B0
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6161F0
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x616364

    /* 0x08 */ char unk_08[0x5];
    /* 0x0D */ u8 unk_0D; // the page on the touch screen
};

extern "C" {
// The three pages' OnButton.
bool FUN_005b0a70(Unk63A3DC* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x5B0A70
bool FUN_005b312c(Unk63A3DC* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x5B312C
bool FUN_005b0650(Unk63A3DC* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x5B0650
}

#endif
