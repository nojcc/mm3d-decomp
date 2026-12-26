// UiDialogLayout, the class whose vtable address point is 0x63CA20: a screen's prompts over the touch screen, the
// window, its buttons, and the black that dims the screen behind it (docs/ui.md "Title and file select"). No assert
// string names it. It derives from the class at 0x63C814 and keeps its slots 2, 3, 5, 6 and 9; its second base, at
// +0x170 (offset to top -0x170), is what slot 7 gives its buttons.
#ifndef MM3D_CLASS_0063CA20_H
#define MM3D_CLASS_0063CA20_H

#include "global.h"
#include "grezzo/class_0063c814.h"

// The second base, which a button's +0x184 points to. Its slots are not read yet.
struct UiDialogButtonHandler {
    virtual void vfunc_00();
};

// A button's layout, as far as slot 7 sets it up.
struct UiDialogButton {
    void SetHandler(UiDialogButtonHandler* h) {
        handler = h;
    }

    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ UiDialogButtonHandler* handler;
};

struct UiDialogLayout : Unk63C814, UiDialogButtonHandler {
    virtual ~UiDialogLayout();                                              // [0] 0x600004
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, s32 extra); // [4] 0x5FFC8C
    virtual void vfunc_1C(void* arg); // [7] 0x5FF6AC: finds its widgets, players and animations by name
    virtual void vfunc_20();          // [8] 0x5FF540: clears them and the fields after them

    /* 0x174 */ uint8_t unk_174;
    /* 0x175 */ uint8_t unk_175;
    /* 0x176 */ uint8_t unk_176;
    /* 0x178 */ void* unk_178;              // FUN_0012cae0's "e_message"
    /* 0x17C */ UiDialogButton* buttons[6]; // D_006564D8's widgets' layouts
    /* 0x194 */ UiAnimPlayer* players[3];   // D_006564F0's
    /* 0x1A0 */ void* anims[22];            // D_006564FC's
    /* 0x1F8 */ UiWidget* touchRect;        // window_touch_rect_n
    /* 0x1FC */ UiWidget* cursor;           // cursor_g, shown while there are two or more buttons (FUN_005ff5e4)
    /* 0x200 */ int32_t unk_200;
    /* 0x204 */ int32_t unk_204; // how many buttons it shows, for the cursor
    /* 0x208 */ int32_t unk_208; // 1: the cursor plays anims[6], else anims[7]
    /* 0x20C */ int32_t unk_20C;
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ uint8_t unk_214;
    /* 0x215 */ uint8_t unk_215;
    /* 0x216 */ uint8_t unk_216;
    /* 0x217 */ uint8_t unk_217;
    /* 0x218 */ uint8_t unk_218;
    /* 0x219 */ char unk_219[0x19B];
    /* 0x3B4 */ UiWidget* window; // window_g
    /* 0x3B8 */ char unk_3B8[0x3C];
    /* 0x3F4 */ UiWidget* blackScreen; // black_screen_g, the touch screen's 320x240 from its top left
}; // size = 0x3F8 (at least)

extern "C" {
extern const char* D_006564D8[]; // 0x006564D8: the buttons' widgets
extern const char* D_006564F0[]; // 0x006564F0: the players
extern const char* D_006564FC[]; // 0x006564FC: the animations
extern const s32 D_0061EEC8;     // 0x0061EEC8: what unk_204 starts at

void* FUN_0012cae0(void* layout, const char* name); // 0x12CAE0: finds by name among the pointers at +0x15C
void FUN_005ff5e4(UiDialogLayout* self, s32 toEnd); // 0x5FF5E4: the cursor, and its animation (its end if toEnd)
}

#endif
