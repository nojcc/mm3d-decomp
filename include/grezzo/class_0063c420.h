// The class whose vtable address point is 0x63C420 (header at 0x63C418): slot 2 is Unk63C814's (0x5FD538), so it
// shares that class's base; slot 8 (0x5F71C8) clears its 14 entries at +0x17C and the fields after them. No assert
// string names it. It is the layout Joker.Main.Play.HintMovie.MenuHintMovie, which FUN_0010fe30 makes: the screen gives
// that layout to FUN_00133a34 (0x11D950), which writes this class's fields.
#ifndef MM3D_CLASS_0063C420_H
#define MM3D_CLASS_0063C420_H

#include "global.h"
#include "grezzo/button_listener.h"
#include "grezzo/class_0063c814.h"

// One of the 14 entries slot 8 clears, 0x30 bytes.
struct Unk63C420Entry {
    /* 0x00 */ UiStateLayout* layout; // the button
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ UiWidget* unk_14; // touched instead of a button without a song
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x4];
}; // size = 0x30

struct Unk63C420;

extern "C" {
void FUN_005f6c9c(Unk63C420* self, s32 index, bool sound); // 0x5F6C9C: moves the cursor to a button
// 0x5F78B4: steps the buttons; whether none was touched, or arg3
bool FUN_005f78b4(Unk63C420* self, bool pressed, bool held, bool arg3, f32 step, f32 x, f32 y);
void FUN_005f7478(Unk63C420* self, s32 index, bool on);   // 0x5F7478: shows an entry on or off
s32 FUN_00611230(Unk63C420* self, UiStateLayout* button); // 0x611230: which entry holds button, or 13
}

struct Unk63C420 : Unk63C814, UiButtonListener {
    virtual ~Unk63C420();                                                     // [0] 0x5F7D38, [1] 0 (--vfe)
    virtual void vfunc_10(void* a, void* b, void* c, float speed, s32 extra); // [4] 0x5F7A3C
    virtual void vfunc_1C(void* arg);                                         // [7] 0x5F76F8
    virtual void vfunc_20(); // [8] 0x5F71C8: clears the entries and the fields after them

    // The second base's (table at 0x63C45C).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x6148E4
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x61473C
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x6147B4

    /* 0x174 */ struct Unk63A9F4* unk_174; // FUN_00133a34 stores it
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x2];
    /* 0x17C */ Unk63C420Entry entries[14];
    /* 0x41C */ UiAnimPlayer* unk_41C;
    /* 0x420 */ UiAnim* unk_420;
    /* 0x424 */ UiAnim* unk_424;
    /* 0x428 */ UiAnim* unk_428;
    /* 0x42C */ UiAnim* unk_42C;
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ struct Unk10FE30* owner;
    /* 0x438 */ u8 unk_438;
    /* 0x43C */ s32 unk_43C;
};

#endif
