// The class whose vtable address point is 0x63C5F4 (header at 0x63C5EC): the layout
// Joker.Main.Play.HintMovie.MenuHintMovieHint. No assert string names it. It derives from the class at 0x63C814, and
// its second base, at +0x170, is what its buttons call.
#include "global.h" // before the guard: global.h ends with MessageWindow, whose bases these are
#ifndef MM3D_CLASS_0063C5F4_H
#define MM3D_CLASS_0063C5F4_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063c814.h"

// One of its twelve cells: the vtable address point is 0x63C5E4.
struct Unk63C5E4 {
    Unk63C5E4();          // 0x5F9A94
    virtual ~Unk63C5E4(); // 0x5F9AD0

    /* 0x04 */ struct Unk63C5F4* screen;
    /* 0x08 */ UiLayout* layout;
    /* 0x0C */ UiStateLayout* unk_0C;
    /* 0x10 */ UiWidget* unk_10;
    /* 0x14 */ UiLayout* unk_14;
    /* 0x18 */ UiWidget* unk_18;
    /* 0x1C */ UiWidget* unk_1C;
    /* 0x20 */ UiWidget* unk_20;
    /* 0x24 */ UiWidget* unk_24;
    /* 0x28 */ UiWidget* unk_28;
}; // size = 0x2C

struct Unk63C5F4 : Unk63C814, UiButtonListener {
    Unk63C5F4();                                                              // 0x5F9AD4
    virtual ~Unk63C5F4();                                                     // [0] 0x5F9B74
    virtual void vfunc_10(void* a, void* b, void* c, float speed, s32 extra); // [4] 0x5F96A8
    virtual void vfunc_1C(void* arg);                                         // [7] 0x5F91C8
    virtual void vfunc_20();                                                  // [8] 0x5F8F44

    // Its listener's three, in the second vtable (0x63C630). Each also has a 0 slot in the first (--vfe), which puts
    // the second 0x3C past the first (0x5F9AEC).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // 0x614B7C
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // 0x6149A8
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // 0x614A20

    // The screen's (0x11D9A4), stored at 0x1342B8; its slot 0 is told unk_179 (0x5F9630).
    /* 0x174 */ struct Unk63A7F0* unk_174;
    /* 0x178 */ u8 unk_178; // a state
    /* 0x179 */ u8 unk_179; // 1 or 2
    /* 0x17C */ Unk63C5E4 cells[12];
    /* 0x38C */ UiWidget* unk_38C;
    /* 0x390 */ UiWidget* unk_390;
    // These three get the listener (0x5F92E4, 0x5F9310, 0x5F9348).
    /* 0x394 */ UiStateLayout* unk_394;
    /* 0x398 */ UiStateLayout* unk_398;
    /* 0x39C */ UiStateLayout* unk_39C;
    /* 0x3A0 */ UiAnimPlayer* player;
    /* 0x3A4 */ UiAnim* anims[6];
    /* 0x3BC */ UiLayout* unk_3BC[4];
    /* 0x3CC */ UiWidget* unk_3CC;
    /* 0x3D0 */ UiLayout* unk_3D0;
    /* 0x3D4 */ s32 items[64]; // unk_4D4 ids (0x134334); the length isn't shown
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ struct Unk10FE30* owner;
    /* 0x4DC */ s32 unk_4DC;
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
}; // size = 0x4E8

#endif
