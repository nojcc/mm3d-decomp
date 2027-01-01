// The class whose vtable address point is 0x63A650 (header at 0x63A648). No assert string names it. A screen deriving
// from Unk63A8AC with the shape of Unk63A5D0: a layout at +0x28, two layout animation players and up to 24 more
// layouts, and a second base for its buttons' calls.
#ifndef MM3D_CLASS_0063A650_H
#define MM3D_CLASS_0063A650_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063a8ac.h"

struct Unk63A650 : Unk63A8AC, UiButtonListener {
    virtual ~Unk63A650();                    // [0] 0x5BE0C4
    void vfunc_08();                         // [2] 0x5BCFCC: the base's
    void vfunc_10();                         // [4] 0x5BDE30: the base's
    int vfunc_18(UiScreenContext* context);  // [6] 0x5BD9D4: the base's
    void DrawCursor();                       // [9] 0x5BD400
    void vfunc_28(UiScreenContext* context); // [10] 0x5BDE34
    int vfunc_2C(UiScreenContext* context);  // [11] 0x5BD4E8
    void vfunc_30(UiScreenContext* context); // [12] 0x5BD464
    void vfunc_38(UiScreenContext* context); // [14] 0x5BD288
    Vec3f* vfunc_4C(s32 column, s32 row);    // [19] 0x60A8E0
    // The second vtable, whose slots take a pointer into the screen.
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x615234
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x5BCFD0, through 0x61529C
    // Whether layout is one of unk_50's, and which column and row of six to a row. 0x5BCFD0 has it in line: it tests
    // the addresses of its own column and row against NULL (0x5BD014, 0x5BD030). Unk63A5D0's is a function, 0x5BC0FC.
    bool FindCell(UiLayout* layout, s32* column, s32* row) {
        s32 i;

        for (i = 0; i < 24; i++) {
            if (unk_50[i] == layout) {
                if (column != NULL) {
                    *column = i % 6;
                }
                if (row != NULL) {
                    *row = i / 6;
                }
                return true;
            }
        }
        return false;
    }
    // 0x60A8FC: whether a mask's cell is lit: not for a transformation mask, nor, with a mask on, for the item
    // of the button pressed last
    bool FUN_0060a8fc(UiScreenContext* context, u8 item);

    /* 0x28 */ UiLayout* unk_28; // queue 5, order 1
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ UiAnimPlayer* unk_30;
    /* 0x34 */ char unk_34[0x4];
    /* 0x38 */ UiAnim* unk_38; // what vfunc_28 plays on unk_30
    /* 0x3C */ UiAnimPlayer* unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ UiAnim* unk_44; // what vfunc_28 plays on unk_3C, unless it is playing it already
    /* 0x48 */ UiStateLayout* unk_48[2];
    /* 0x50 */ UiLayout* unk_50[24]; // queue 5, order 2
    /* 0xB0 */ char unk_B0[0x60];
    /* 0x110 */ Vec3f cellPositions[4][7]; // by row and column; slot 19 gives one
    /* 0x260 */ char unk_260[0x1];
    /* 0x261 */ s8 unk_261[2]; // a cell's column and row
};

#endif
