// The Items screens' base (vtable address point 0x63A7FC, header at 0x63A7F4; gItemsUiScreen and gMasksUiScreen), whose
// first base is Unk63A0DC. Its other slots are written as C functions (include/z3Dui.h); slot 8 calls the base's
// Update, a member, so it is written here. No assert string names it.
#ifndef MM3D_CLASS_0063A7FC_H
#define MM3D_CLASS_0063A7FC_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063a0dc.h"

struct ItemScreen : Unk63A0DC, UiButtonListener {
    ItemScreen();                          // 0x5C2A00
    virtual ~ItemScreen();                 // [0] 0x5C2A40
    void Update(UiScreenContext* context); // [8] 0x5A1BC8: the base's (a tail call armlink made a NOP)
    // [22] to [36] are its own.
    virtual void vfunc_58();
    // [23] to [25] are 0: the second vtable (0x63A898, at +0x20) has them.
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x5C0388
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6146FC
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x614724
    virtual void vfunc_68();
    virtual void SetCellPos(s32 column, s32 row, Vec3f* pos);            // [27] where a cell goes
    virtual void vfunc_70(s32 column, s32 row, f32* width, f32* height); // [28] a cell's size
    virtual u8 GetGridItem(s32 column, s32 row);                         // [29] the save's grid byte under a cell
    virtual void vfunc_78();
    virtual void vfunc_7C();
    virtual u8 GetSlotItem(s32 slot); // [32] the item in an inventory slot
    virtual void vfunc_84();
    virtual ItemIconButton* GetCell(s32 column, s32 row); // [34]
    virtual void vfunc_8C();
    virtual void vfunc_90();

    s8 GetUnk9D() const; // no copy in the game (symbols/removed.csv)

    /* 0x24 */ struct UiLayout* titleBar;       // the top screen's title and clock, queue 3
    /* 0x28 */ struct UiLayout* topDim;         // over play on the top screen, queue 0
    /* 0x2C */ struct UiLayout* buttonIcons[4]; // in the item buttons' column, queue 5
    /* 0x3C */ struct UiWidget* buttonSpots[4]; // where they go in the page
    /* 0x4C */ struct UiLayout* buttonSlots[4]; // what those hold in the page's own layout
    /* 0x5C */ UiAnim* inAnim;                  // the base's slot 16 plays it on player
    /* 0x60 */ UiAnim* outAnim;                 // the base's slot 15 sets it on player, stopped
    /* 0x64 */ UiAnimPlayer* player;            // the base's slot 18 says whether it is playing
    /* 0x68 */ struct UiLayout* unk_68;         // Joker.Main.Play.SubMenu.DropSpot, queue 5
    /* 0x6C */ struct UiLayout* unk_6C;         // an ItemIcon, as unk_70 is
    /* 0x70 */ struct UiLayout* unk_70;         // queue 5 while unk_9E is set
    /* 0x74 */ struct UiWidget* buttonFrames[4];
    /* 0x84 */ char unk_84[0x19];
    /* 0x9D */ int8_t unk_9D; // the Items and Masks builds open the page with it, else show it open
    /* 0x9E */ uint8_t unk_9E;
    /* 0x9F */ uint8_t state; // 2 while browsing
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x2];
    /* 0xA3 */ uint8_t buttonColumn; // 5 on Items, 6 on Masks, 0xFF to start with
    /* 0xA4 */ char unk_A4[0x2];
    /* 0xA6 */ u8 unk_A6;
    /* 0xA7 */ char unk_A7[0x1];
    /* 0xA8 */ struct UiLayout* tabs[3]; // Return, Items and Masks
    /* 0xB4 */ struct UiLayout* held[2]; // cells or icons being moved, drawn over the rest
    /* 0xBC */ uint16_t unk_BC;          // each screen's slot 26 sets it to 1 as state 10 ends
    /* 0xBE */ char unk_BE[0x2];
    /* 0xC0 */ struct UiLayout* page; // grid, tabs, item buttons' column and Return, queue 5
    /* 0xC4 */ UiAnim* unk_C4;        // the one the builds play on it
    /* 0xC8 */ UiAnim* unk_C8;        // the animation the Items screen's slot 10 plays on unk_CC
    /* 0xCC */ UiAnimPlayer* unk_CC;  // the Items and Masks screens' slot 11 waits for it to stop
}; // size = 0xD0

// The Items screen (vtable 0x639EE4) and the Masks screen (0x639F94): each cell's place, by row and column (the item
// buttons' column last).
struct ItemsScreen : ItemScreen {
    void InitLayouts(UiScreenContext* context); // [7] 0x59E734

    /* 0x0D0 */ UiLayout* cells[20];
    /* 0x120 */ UiWidget* spots[20]; // where each cell goes in the page
    /* 0x170 */ UiLayout* slots[20]; // what the spots hold in state 1
    /* 0x1C0 */ Vec3f cellPos[4][6];
};

struct MasksScreen : ItemScreen {
    void InitLayouts(UiScreenContext* context); // [7] 0x59F934

    void FindSpots() {
        MaskSpotNames names = D_00620CE8;

        FUN_00159864(page, names.names, spots, 24);
    }

    /* 0x0D0 */ UiLayout* cells[24];
    /* 0x130 */ UiWidget* spots[24]; // where each cell goes in the page
    /* 0x190 */ UiLayout* slots[24]; // what the spots hold in state 1
    /* 0x1F0 */ Vec3f cellPos[4][7];
};

extern "C" {
bool FUN_0060abc0(ItemScreen* self, s32 x, s32 y, s32* column, s32* row);    // 0x60ABC0
bool FUN_005c1cc8(ItemScreen* self, s32 x, s32 y, UiScreenContext* context); // 0x5C1CC8
bool FUN_005bfdd0(ItemScreen* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x5BFDD0
}

#endif
