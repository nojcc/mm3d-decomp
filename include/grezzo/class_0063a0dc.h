// The class whose vtable address point is 0x63A0DC (header at 0x63A0D4), built by the constructor at 0x5A1BFC. No
// assert string names it. It is the base of the pause and file select screens (z3Dui.h): ItemScreen's first fields
// are its, and their vtables keep its slots where they don't override them. Slot 7 is a screen's build and slot 8
// its update (OPTIONS_SCREEN_INIT_SLOT, OPTIONS_SCREEN_UPDATE_SLOT); slots 13 and 19 to 21 are pure.
#ifndef MM3D_CLASS_0063A0DC_H
#define MM3D_CLASS_0063A0DC_H

#include "global.h"

struct LayoutDrawManager;
struct UiLayout;

struct Unk63A0DC {
    virtual ~Unk63A0DC();                            // [0] 0x5A1C18; [1] (deleting) is 0
    virtual void vfunc_08();                         // [2] 0x5A1064
    virtual void vfunc_0C();                         // [3] 0
    virtual void vfunc_10();                         // [4] 0x5A1BD0: empty
    virtual void vfunc_14();                         // [5] 0
    virtual int vfunc_18(UiScreenContext* context);  // [6] 0x5A1BC0: returns 1
    virtual void Init(UiScreenContext* context);     // [7] 0x5A1BB4: clears cursorsShown
    virtual void Update(UiScreenContext* context);   // [8] 0x5A1BCC: empty
    virtual void DrawCursor();                       // [9] 0x5A1B48 (ItemScreen_DrawCursor)
    virtual void vfunc_28(UiScreenContext* context); // [10] 0x5A1BD4: closes the message window
    virtual int vfunc_2C(UiScreenContext* context);  // [11] 0x5A1BAC: returns 1
    virtual void vfunc_30(UiScreenContext* context); // [12] 0x5A1BA4: empty
    virtual void vfunc_34() = 0;
    virtual void vfunc_38(UiScreenContext* context); // [14] 0x5A1358: steps its layouts
    virtual void vfunc_3C();                         // [15] 0
    virtual void vfunc_40();                         // [16] 0x5A1410
    virtual void vfunc_44();                         // [17] 0x5A15A8
    virtual void vfunc_48();                         // [18] 0
    virtual void vfunc_4C() = 0;
    virtual void vfunc_50() = 0;
    virtual void vfunc_54() = 0;

    /* 0x04 */ UiLayout* touchBackground; // queue 4
    /* 0x08 */ UiLayout* cursors[2];      // queue 5, cursors[i] while bit i of cursorsShown is set
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ uint8_t cursorsShown;
    /* 0x1D */ uint8_t unk_1D;
};

extern "C" {
LayoutDrawManager* LayoutDrawManager_Get(void);                                              // 0x1696C8
void LayoutDrawManager_Draw(LayoutDrawManager* mgr, UiLayout* layout, s32 queue, s32 order); // 0x17EAFC
void UiLayout_Calc(UiLayout* layout, f32 step);                                              // 0x1619A0
void Play_UiUpdated(PlayState* play);                                                        // 0x161964
}

// Cleared by Unk63A0DC's slot 10 before it closes the message window.
extern s32 D_00656010;

#endif
