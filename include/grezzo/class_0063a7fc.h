// The Items screens' base (vtable address point 0x63A7FC, header at 0x63A7F4) as a class deriving from Unk63A0DC. Its
// other slots are written as C functions on ItemScreen (include/z3Dui.h); slot 8 calls the base's Update, a member,
// so it is written here. No assert string names it.
#ifndef MM3D_CLASS_0063A7FC_H
#define MM3D_CLASS_0063A7FC_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063a0dc.h"

struct Unk63A7FC : Unk63A0DC, UiButtonListener {
    Unk63A7FC();                           // 0x5C2A00
    virtual ~Unk63A7FC();                  // [0] 0x5C2A40
    void Update(UiScreenContext* context); // [8] 0x5A1BC8: the base's (a tail call armlink made a NOP)
    // [22] to [36]: ItemScreenVtable's slots of the same numbers (include/z3Dui.h)
    virtual void vfunc_58();
    // [23] to [25] are 0: the second vtable (0x63A898, at +0x20) has them.
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x5C0388
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6146FC
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x614724
    virtual void vfunc_68();
    virtual void vfunc_6C();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7C();
    virtual void vfunc_80();
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8C();
    virtual void vfunc_90();

    s8 GetUnk9D() const; // no copy in the game (symbols/removed.csv)

    /* 0x24 */ char unk_24[0x79];
    /* 0x9D */ s8 unk_9D; // ItemScreen's fields from here on
    /* 0x9E */ u8 unk_9E;
    /* 0x9F */ u8 unk_9F;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x2];
    /* 0xA3 */ u8 unk_A3; // 0xFF to start with
    /* 0xA4 */ char unk_A4[0x2];
    /* 0xA6 */ u8 unk_A6;
    /* 0xA7 */ char unk_A7[0x15];
    /* 0xBC */ u16 unk_BC;
    /* 0xC0 */ UiLayout* page;
    /* 0xC4 */ void* unk_C4;
    /* 0xC8 */ void* unk_C8;
    /* 0xCC */ UiAnimPlayer* unk_CC;
}; // size = 0xD0

// The Items screen (vtable 0x639EE4) and the Masks screen (0x639F94): each cell's place, by row and column (the item
// buttons' column last).
struct ItemsScreen : Unk63A7FC {
    void InitLayouts(UiScreenContext* context); // [7] 0x59E734

    void SetCellPos(s32 column, s32 row, UiWidget* spot) {
        cellPos[row][column] = ((PlaceElement*)spot->element)->pos;
    }

    /* 0x0D0 */ UiLayout* cells[20]; // ItemScreen's cells
    /* 0x120 */ UiWidget* spots[20]; // where each cell goes in the page
    /* 0x170 */ UiLayout* slots[20]; // what the spots hold in state 1
    /* 0x1C0 */ Vec3f cellPos[4][6];
};

struct MasksScreen : Unk63A7FC {
    void InitLayouts(UiScreenContext* context); // [7] 0x59F934

    void SetCellPos(s32 column, s32 row, UiWidget* spot) {
        cellPos[row][column] = ((PlaceElement*)spot->element)->pos;
    }
    void FindSpots() {
        MaskSpotNames names = D_00620CE8;

        FUN_00159864(page, names.names, (void**)spots, 24);
    }

    /* 0x0D0 */ UiLayout* cells[24]; // ItemScreen's cells
    /* 0x130 */ UiWidget* spots[24]; // where each cell goes in the page
    /* 0x190 */ UiLayout* slots[24]; // what the spots hold in state 1
    /* 0x1F0 */ Vec3f cellPos[4][7];
};

extern "C" {
bool FUN_005c1cc8(Unk63A7FC* self, s32 x, s32 y, UiScreenContext* context); // 0x5C1CC8
bool FUN_005bfdd0(Unk63A7FC* self, UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                  UiScreenContext* context); // 0x5BFDD0
}

#endif
