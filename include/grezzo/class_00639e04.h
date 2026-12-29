// The Map screen (gMapUiScreen): the class whose vtable address point is 0x639E04 (header at 0x639DFC), which the
// static initializer (0x61A530) stores in it. No assert string names it. Of its own methods only what its buttons call
// is declared; the others are C functions (include/z3Dui.h).
#ifndef MM3D_CLASS_00639E04_H
#define MM3D_CLASS_00639E04_H

#include "grezzo/button_listener.h"

struct MapScreen : Unk63A054, UiButtonListener {
    virtual ~MapScreen(); // [0] 0x599E3C

    // The second vtable (0x639E50).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x615728
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6155D8
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x61563C

    // What its listener's slot 0 hands on to, as Unk639E64's does.
    bool PressButton(UiStateLayout* button, UiScreenContext* context);

    /* 0x008 */ char unk_008[0xC];
    /* 0x014 */ UiLayout* unk_014;
    /* 0x018 */ struct UiLayout* page;    // the loupe or the arrows, A's button, the place name, Return
    /* 0x01C */ struct UiLayout* info;    // the top screen's place name and X's prompt
    /* 0x020 */ struct UiLayout* unk_020; // a title bar's kind (FUN_005f8934)
    /* 0x024 */ char unk_024[0x10];
    /* 0x034 */ struct UiWidget* unk_034; // the four FUN_00595f38 shows while the map goes on past the screen
    /* 0x038 */ struct UiWidget* unk_038;
    /* 0x03C */ struct UiWidget* unk_03C;
    /* 0x040 */ struct UiWidget* unk_040;
    /* 0x044 */ char unk_044[0x28];
    /* 0x06C */ void* model; // slot 2 makes it (Unk1D7194, include/unk_17f1f4.h)
    /* 0x070 */ char unk_070[0x6DE];
    /* 0x74E */ uint8_t unk_74E; // FUN_00593450 picks among four requests by it
    /* 0x74F */ char unk_74F[0x1];
    /* 0x750 */ int32_t unk_750; // its slot 11 counts it down to 0
    /* 0x754 */ int32_t unk_754; // the frames its slot 11 has found it done
    /* 0x758 */ char unk_758[0x4];
    /* 0x75C */ float loupeX; // the touch point, x clamped to 244
    /* 0x760 */ float loupeY;
    /* 0x764 */ char unk_764[0x10];
    /* 0x774 */ int32_t unk_774; // FUN_00593450 keeps it at 0 or more and passes its low byte to FUN_005f35b0
    /* 0x778 */ char unk_778[0x14];
    /* 0x78C */ int8_t unk_78C; // passed to FUN_005f3808
    /* 0x78D */ char unk_78D[0x1];
    /* 0x78E */ uint8_t unk_78E;
    /* 0x78F */ char unk_78F[0x1];
    /* 0x790 */ uint8_t unk_790; // set when a button is pressed
    /* 0x791 */ uint8_t unk_791; // FUN_00593360 sets it
}; // size = 0x792 (at least)

extern "C" {
// 0x593450: starts the message with this index, or for -1 goes back to the place name
void FUN_00593450(MapScreen* self, UiScreenContext* context, s32 index);
}

#endif
