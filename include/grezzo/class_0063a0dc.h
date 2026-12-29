// The class whose vtable address point is 0x63A0DC (header at 0x63A0D4), built by the constructor at 0x5A1BFC. No
// assert string names it. It is the base of the pause and file select screens (z3Dui.h): ItemScreen's first fields
// are its, and their vtables keep its slots where they don't override them. Slot 7 is a screen's build and slot 8
// its update (OPTIONS_SCREEN_INIT_SLOT, OPTIONS_SCREEN_UPDATE_SLOT); slots 13 and 19 to 21 are pure.
#ifndef MM3D_CLASS_0063A0DC_H
#define MM3D_CLASS_0063A0DC_H

#include "global.h"
#include "grezzo/ui_layouts.h"

struct LayoutDrawManager;
struct UiLayout;

struct Unk63A0DC {
    Unk63A0DC();                                     // 0x5A1BFC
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
    virtual void vfunc_38(UiScreenContext* context);                          // [14] 0x5A1358: steps its layouts
    virtual void vfunc_3C();                                                  // [15] 0
    virtual void vfunc_40();                                                  // [16] 0x5A1410
    virtual void vfunc_44();                                                  // [17] 0x5A15A8
    virtual void vfunc_48();                                                  // [18] 0
    virtual Vec3f* vfunc_4C(s32 column, s32 row) = 0;                         // [19] a cell's place
    virtual void vfunc_50(UiScreenContext* context, s32 column, s32 row) = 0; // [20] the cursor enters a cell
    virtual void vfunc_54(UiScreenContext* context, s32 column, s32 row) = 0; // [21] it leaves one

    /* 0x04 */ UiLayout* touchBackground;      // queue 4
    /* 0x08 */ UiLayout* cursors[2];           // queue 5, cursors[i] while bit i of cursorsShown is set
    /* 0x10 */ UiAnimPlayer* cursorPlayers[2]; // each cursor's "main" player (vfunc_08)
    /* 0x18 */ s8 cell[2];                     // the cursor's column and row; FUN_005a15b4 swaps them with unk_1A
    /* 0x1A */ s8 unk_1A[2];
    /* 0x1C */ uint8_t cursorsShown;
    /* 0x1D */ uint8_t unk_1D;
};

extern "C" {
void FUN_005a15b4(Unk63A0DC* self);             // 0x5A15B4
void FUN_005a1b00(Unk63A0DC* self, bool shown); // 0x5A1B00: cursorsShown's bit 1
void FUN_005a1674(Unk63A0DC* self, Vec3f* pos); // 0x5A1674: places the first cursor
void FUN_005a1a54(Unk63A0DC* self, Vec3f* pos); // 0x5A1A54: places the second
// 0x5A1414: moves the cursor to a cell, telling slots 20 and 21 when notify is set
void FUN_005a1414(Unk63A0DC* self, UiScreenContext* context, s8 column, s8 row, s32 notify);
// 0x5A1910: the same for the second cursor and unk_1A, placing it only when place is set
void FUN_005a1910(Unk63A0DC* self, UiScreenContext* context, s8 column, s8 row, s32 notify, s32 place);
}

// The Items and Masks screens (include/grezzo/class_0063a7fc.h) and their second base.
struct ItemsScreen;
struct MasksScreen;
struct UiButtonListener;

extern "C" {
LayoutDrawManager* LayoutDrawManager_Get(void);                                              // 0x1696C8
void LayoutDrawManager_Draw(LayoutDrawManager* mgr, UiLayout* layout, s32 queue, s32 order); // 0x17EAFC
void UiLayout_Calc(UiLayout* layout, f32 step);                                              // 0x1619A0
void Play_UiUpdated(PlayState* play);                                                        // 0x161964
extern const Color_RGBAf D_0061FA00;                                                         // white
// Draws the window, a layout, with a matrix, a colour and a texture matrix that change nothing. arg1 is not used.
void FUN_00196adc(MessageWindow* window, s32 arg1, f32 step); // 0x196ADC
// The Items and Masks screens' grid slots (vtables 0x639EE4 and 0x639F94): 28 gives a cell's size, 29 the save's grid
// byte under it and 34 its layout; column 5 on Items and 6 on Masks is the item buttons' column.
void FUN_0060a548(ItemScreen* self, s32 column, s32 row, f32* width, f32* height); // 0x60A548: Items' slot 28
u8 FUN_0060a588(ItemScreen* self, s32 column, s32 row);                            // 0x60A588: Items' slot 29
Vec3f* FUN_0060a570(ItemsScreen* self, s32 column, s32 row); // 0x60A570: Items' slot 19, a cell's place
u8 FUN_00200e48(ItemScreen* self, s32 slot);                 // 0x200E48: Items' slot 32, Inventory_GetSlotItem
u8 FUN_0060a5a8(ItemsScreen* self, s32 column, s32 row);     // 0x60A5A8: Items' slot 30, the item in a cell
void FUN_0060a5b4(ItemScreen* self, s32 column, s32 row, f32* width, f32* height); // 0x60A5B4: Masks' slot 28
u8 FUN_0060a5fc(ItemScreen* self, s32 column, s32 row);                            // 0x60A5FC: Masks' slot 29
Vec3f* FUN_0060a5e0(MasksScreen* self, s32 column, s32 row);    // 0x60A5E0: Masks' slot 19, a cell's place
u8 FUN_0023d77c(ItemScreen* self, s32 slot);                    // 0x23D77C: Masks' slot 32, FUN_0023d784
u8 FUN_0060a61c(MasksScreen* self, s32 column, s32 row);        // 0x60A61C: Masks' slot 30, the item in a cell
UiLayout* FUN_005bfda0(ItemsScreen* self, s32 column, s32 row); // 0x5BFDA0: Items' slot 34
UiLayout* FUN_0059f6ac(MasksScreen* self, s32 column, s32 row); // 0x59F6AC: Masks' slot 34
UiLayout* FUN_005bfdc4(ItemScreen* self, s32 row);              // 0x5BFDC4: the item buttons' column's icon in a row
ItemIcon* FUN_005c0f5c(ItemScreen* self, s32 column,
                       s32 row); // 0x5C0F5C: the Items screens' base's slot 33, a cell's icon
// 0x5C2250: whether a layout is one of buttonIcons, and its row
s32 FUN_005c2250(ItemScreen* self, UiLayout* layout, s32* row);
// Slot 35 finds a layout's cell (column and row; the item buttons' column through FUN_005c2250), slot 36 an item's.
s32 FUN_0059e30c(ItemsScreen* self, UiLayout* layout, s32* column, s32* row); // 0x59E30C: Items' slot 35
s32 FUN_0059e4d4(ItemScreen* self, s32 item, s32* column, s32* row);          // 0x59E4D4: Items' slot 36
s32 FUN_0059f410(MasksScreen* self, UiLayout* layout, s32* column, s32* row); // 0x59F410: Masks' slot 35
s32 FUN_0059f6d0(ItemScreen* self, s32 item, s32* column, s32* row);          // 0x59F6D0: Masks' slot 36
// The Items screens' base calls Unk63A0DC's slot 17 as FUN_005a15a8 (include/functions.h). Its slot 16 starts with a
// call the linker removed, probably to Unk63A0DC's own empty slot 16, FUN_005a1410 (symbols/removed.csv, RemovedCall).
// 0x5C280C: the Items screens' base's slot 6, whether the play state's archive at +0x11010 is loaded
s32 FUN_005c280c(ItemScreen* self, UiScreenContext* context);
s32 FUN_0059fbec(ItemScreen* self, UiScreenContext* context);  // 0x59FBEC: Masks' slot 6, the base's
void FUN_0059ff7c(ItemScreen* self, UiScreenContext* context); // 0x59FF7C: Masks' slot 4
void FUN_005c13cc(ItemScreen* self); // 0x5C13CC: the Items screens' base's slot 16, opening the title bar
// The screens' builds: 0x5C0F74 sets the item buttons' column up in a page, with the screen's second base; 0x5C2674 is
// the base's.
void FUN_005c0f74(ItemScreen* self, UiLayout* page, UiButtonListener* listener);
void FUN_005c2674(ItemScreen* self, UiScreenContext* context);
void FUN_005bfd68(ItemScreen* self, UiScreenContext* context, u8 state, s32 arg3); // 0x5BFD68: changes the state
void FUN_0059e1dc(ItemsScreen* self, UiScreenContext* context, const TouchInput* touch, f32 step); // 0x59E1DC: Items'
void FUN_0059f2dc(MasksScreen* self, UiScreenContext* context, const TouchInput* touch, f32 step); // 0x59F2DC: Masks'
void FUN_00133af4(ItemScreen* self); // 0x133AF4: the Items screens' base's slot 17, closing it
}

// A layout's step at 30 frames a second, if there is one.
static inline void UiLayout_CalcIfAny(UiLayout* layout) {
    if (layout != NULL) {
        UiLayout_Calc(layout, 1.0f / 30.0f);
    }
}

// The window that is current (Unk63A994's slot 0 compares one with it). Cleared by Unk63A0DC's slot 10 before it closes
// the message window.
extern void* D_00656010;

// The names of the panes that mark each cell's place, by index.
extern const char* D_0065696C[20];
extern const char* D_006568B8[4]; // 0x006568B8: the item buttons' spots
extern const char* D_006568C8[4]; // 0x006568C8: their frames

struct MaskSpotNames {
    const char* names[24];
};
extern const MaskSpotNames D_00620CE8;

#endif
