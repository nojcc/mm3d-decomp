// The class whose vtable address point is 0x63A570 (header at 0x63A568), the file select screen (FileSelectScreen,
// include/z3Dui.h, has its fields). It derives from Unk63A054 and from a second base at +4, and holds the object at
// vtable 0x63CD68 at +0x64. No assert string names it.
#ifndef MM3D_CLASS_0063A570_H
#define MM3D_CLASS_0063A570_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063a708.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063ca20.h"
#include "grezzo/class_0063cef8.h"

// One of the three files' plates (FileSelectScreen's plates).
struct UiFilePlate : UiLayout {
    /* 0x164 */ UiStateLayout* button;
};

struct Unk63A570 : Unk63A054, UiButtonListener {
    Unk63A570();          // 0x5BBDD4
    virtual ~Unk63A570(); // [0] 0x5BBE00; [1] (deleting) is 0
    // The second vtable (0x63A5BC).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x616774
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6165D0
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x61660C
    virtual void vfunc_40();                         // [16] 0

    // Moves the cursor to the file whose plate button is on; false if it is on none.
    bool FindPlate(UiStateLayout* button) {
        if (plates[0]->button == button) {
            cursor = 0;
            return true;
        }
        if (plates[1]->button == button) {
            cursor = 1;
            return true;
        }
        if (plates[2]->button == button) {
            cursor = 2;
            return true;
        }
        return false;
    }

    /* 0x008 */ UiAnimPlayer* unk_008;
    /* 0x00C */ UiAnimPlayer* unk_00C; // no button works while it plays
    /* 0x010 */ char unk_010[0x1C];
    /* 0x02C */ UiLayout* titleBar;
    /* 0x030 */ UiDialogLayout* dialogs;
    /* 0x034 */ UiStateLayout* unk_034;
    /* 0x038 */ UiStateLayout* unk_038;
    /* 0x03C */ UiStateLayout* unk_03C;
    /* 0x040 */ UiStateLayout* unk_040;
    /* 0x044 */ char unk_044[0x18];
    /* 0x05C */ UiStateLayout* unk_05C;
    /* 0x060 */ TextElement* unk_060;
    /* 0x064 */ Unk63CD68 unk_064;
    /* 0x080 */ UiAnim* unk_080;
    /* 0x084 */ char unk_084[0x8];
    /* 0x08C */ UiAnim* unk_08C;
    /* 0x090 */ char unk_090[0x14];
    /* 0x0A4 */ UiAnimPlayer* unk_0A4;
    /* 0x0A8 */ char unk_0A8[0x4];
    /* 0x0AC */ UiAnim* unk_0AC;
    /* 0x0B0 */ UiFilePlate* plates[3];
    /* 0x0BC */ char unk_0BC[0x424];
    /* 0x4E0 */ UiAnimPlayer* unk_4E0;
    /* 0x4E4 */ char unk_4E4[0xB4];
    /* 0x598 */ UiAnim* unk_598; // what unk_4E0 plays while unk_5D8 is set for the file
    /* 0x59C */ UiAnim* unk_59C; // and while it is clear
    /* 0x5A0 */ char unk_5A0[0xC];
    /* 0x5AC */ UiAnimPlayer* unk_5AC; // its frame is the Start page's button under the cursor, from 1
    /* 0x5B0 */ char unk_5B0[0xC];
    /* 0x5BC */ u8 page; // FILE_SELECT_PAGE_*
    /* 0x5BD */ u8 nextPage;
    /* 0x5BE */ char unk_5BE[0x2];
    /* 0x5C0 */ s32 unk_5C0; // a file: FUN_005b8814 writes its save
    /* 0x5C4 */ char unk_5C4[0x4];
    /* 0x5C8 */ s32 cursor; // the file, or the Start page's button
    /* 0x5CC */ char unk_5CC[0x4];
    /* 0x5D0 */ u8 unk_5D0; // slot 11 is done at once while it is 4
    /* 0x5D1 */ char unk_5D1[0x1];
    /* 0x5D2 */ u8 unk_5D2; // FUN_005b9014 clears it
    /* 0x5D3 */ char unk_5D3[0x5];
    /* 0x5D8 */ u8 unk_5D8[3]; // by file
    /* 0x5DB */ char unk_5DB[0x1];
    /* 0x5DC */ Unk63A268* unk_5DC; // the request in flight
};

extern "C" {
extern struct CommonData D_006B7CA0[];                        // the files' saves
void FUN_005b6fc0(Unk63A570* self, UiScreenContext* context); // 0x5B6FC0
void FUN_005b7a3c(Unk63A570* self, s32 file);                 // 0x5B7A3C
void FUN_005b93c0(Unk63A570* self, s32 file);                 // 0x5B93C0
}

#endif
