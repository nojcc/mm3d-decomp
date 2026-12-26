// OptionsScreen, the class whose vtable address point is 0x63A13C: file select's and the Gear screen's Options screen
// (docs/ui.md "Options"). No assert string names it. It has Unk63A054's slots, and a second vtable pointer at +4 for
// what its buttons call. The destructor is not defined here, so no file emits its vtable.
#ifndef MM3D_CLASS_0063A13C_H
#define MM3D_CLASS_0063A13C_H

#include "grezzo/class_0063a054.h"
#include "grezzo/class_0063a708.h"
#include "grezzo/class_0063c814.h"

// What the Options screen's buttons call.
struct OptionsButtonListener {
    virtual bool vfunc_00(UiStateLayout* button, UiScreenContext* context);
    virtual bool vfunc_04(UiStateLayout* button, s32 arg1, UiScreenContext* context);
    virtual bool OnButton(UiStateLayout* button, s32 arg1, s32 arg2, UiScreenContext* context);
};

// One option's plate on the list.
struct OptionsRow {
    // Shows a choice: a frame of the plate's first player.
    void SetFrame(u8 value) {
        UiAnimPlayer_SetFrame(layout->parts[0], value);
        frame = value;
    }

    /* 0x00 */ void* unk_00;
    /* 0x04 */ Unk63C814* layout;
    /* 0x08 */ UiStateLayout* left;
    /* 0x0C */ UiStateLayout* right;
    /* 0x10 */ UiWidget* unk_10;
    /* 0x14 */ u8 frame;
    /* 0x15 */ u8 unk_15;
}; // size = 0x18

struct OptionsScreen : Unk63A054, OptionsButtonListener {
    // The second vtable (0x63A188).
    virtual bool vfunc_00(UiStateLayout* button, UiScreenContext* context);                     // [0] 0x615BB8
    virtual bool vfunc_04(UiStateLayout* button, s32 arg1, UiScreenContext* context);           // [1] 0x615940
    virtual bool OnButton(UiStateLayout* button, s32 arg1, s32 arg2, UiScreenContext* context); // [2] 0x6159D8

    UiStateLayout* Left(s32 i) {
        return rows[i].left;
    }
    UiStateLayout* Right(s32 i) {
        return rows[i].right;
    }
    // Whether the list shows its second page, or is on its way there.
    bool IsSecondPage() {
        switch (unk_08) {
            case 0:
            case 1:
            case 2:
            case 5:
            case 6:
                return false;
            case 3:
            case 4:
            case 7:
                return true;
            default:
                return false;
        }
    }

    /* 0x008 */ u8 unk_08; // the cursor shows only in 2 and 4
    /* 0x009 */ u8 unk_09; // and only while this is clear
    /* 0x00A */ u8 choice; // the plate chosen, an index of cursorPlaces
    /* 0x00B */ char unk_0B[0x1];
    /* 0x00C */ u16 archiveId; // its archive's, found by its slot 2
    /* 0x00E */ char unk_0E[0x2];
    /* 0x010 */ UiLayout* list;            // the touch screen's option plates on two pages, their tabs, Return; queue 5
    /* 0x014 */ UiLayout* touchBackground; // queue 4
    /* 0x018 */ UiLayout* cursor;          // the frame on the plate chosen, its root moved there; queue 5
    /* 0x01C */ UiLayout* topBackground;   // queue 0
    /* 0x020 */ UiLayout* titleBar;        // "Options" with the clock; queue 2
    /* 0x024 */ OptionsRow rows[OPTIONS_SCREEN_VALUE_COUNT];
    /* 0x0CC */ UiStateLayout* tabs[6]; // Return on each page, the pages' tabs, and the Circle Pad Pro's button
    /* 0x0E4 */ UiAnimPlayer* pagePlayer;
    /* 0x0E8 */ UiAnimPlayer* unk_E8;
    /* 0x0EC */ void* pageAnims[6];
    /* 0x104 */ UiAnimPlayer* cursorPlayer;
    /* 0x108 */ char unk_108[0x4];
    /* 0x10C */ void* cursorAnims[5];
    /* 0x120 */ Unk63CD68 unk_120;
    /* 0x13C */ u8 values[OPTIONS_SCREEN_VALUE_COUNT]; // the options' working copies, by plate
    /* 0x143 */ char unk_143[0x1];
    /* 0x144 */ s32 repeatStep; // the direction held on the pad
    /* 0x148 */ u8 repeatAxis;
    /* 0x149 */ char unk_149[0x3];
    /* 0x14C */ Vec3f cursorPlaces[OPTIONS_CURSOR_PLACES]; // the cursor's root on each plate, both pages
    /* 0x1AC */ u8 unk_1AC;                                // set when file select opened it: closing it goes back there
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ char unk_1AE[0x2];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ Unk63C114Item* unk_1B8; // on the heap; slot 12 takes it off Unk63C114's list and frees it
}; // size = 0x1BC (at least)

extern "C" {
extern const u8 D_00620DAB[4]; // 0x00620DAB: the frame a row's plate shows for each choice

// 0x5A1D84: goes to a page; false when it is already there
bool FUN_005a1d84(OptionsScreen* self, UiScreenContext* context, u8 page);
// 0x5A1F9C: moves the cursor to a plate, with its sound when sound is set
void FUN_005a1f9c(OptionsScreen* self, UiScreenContext* context, u8 choice, bool sound, bool ease);
void FUN_005a22bc(OptionsScreen* self, UiScreenContext* context, u8 row, s32 step); // 0x5A22BC: steps a row's option
void FUN_005a3274(OptionsScreen* self);                                             // 0x5A3274: starts to close
// 0x5A2A2C: shows the hint for a row's choice after delay
void FUN_005a2a2c(OptionsScreen* self, UiScreenContext* context, s32 row, s32 value, f32 delay);
// 0x5A31D4: sets the Free Camera option, which stays as it is while the Circle Pad Pro is off
void FUN_005a31d4(OptionsScreen* self, UiScreenContext* context, u8 value, bool notify);
void OptionsScreen_Commit(OptionsScreen* self, UiScreenContext* context); // 0x5A3640
}

#endif
