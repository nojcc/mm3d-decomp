// The class whose vtable address point is 0x63A5D0 (header at 0x63A5C8). No assert string names it. A screen deriving
// from Unk63A8AC, with a layout at +0x28, two layout animation players and up to 20 more layouts. The screen at
// 0x63A650 has the same shape.
#ifndef MM3D_CLASS_0063A5D0_H
#define MM3D_CLASS_0063A5D0_H

#include "grezzo/button_listener.h"
#include "grezzo/class_0063a8ac.h"

struct Unk63A5D0 : Unk63A8AC, UiButtonListener {
    virtual ~Unk63A5D0();                    // [0] 0x5C2B38
    void vfunc_08();                         // [2] 0x5C2A44: the base's (a tail call armlink made a NOP)
    void vfunc_10();                         // [4] 0x5C2AE0: the base's (a tail call armlink made a NOP)
    int vfunc_18(UiScreenContext* context);  // [6] 0x5C2AD4: the base's (a tail call armlink made a NOP)
    void DrawCursor();                       // [9] 0x5BC208
    void vfunc_28(UiScreenContext* context); // [10] 0x5BCD48
    int vfunc_2C(UiScreenContext* context);  // [11] 0x5BC2F0
    void vfunc_30(UiScreenContext* context); // [12] 0x5BC26C
    void vfunc_38(UiScreenContext* context); // [14] 0x5BBF54
    Vec3f* vfunc_4C(s32 column, s32 row);    // [19] 0x60A8C8
    // The second vtable (0x63A63C).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x61514C
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6150CC
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x615134

    /* 0x28 */ UiLayout* unk_28; // queue 5, order 1
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ UiAnim* unk_30; // what vfunc_28 plays on unk_34
    /* 0x34 */ UiAnimPlayer* unk_34;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ UiAnim* unk_3C; // what vfunc_28 plays on unk_40, unless it is playing it already
    /* 0x40 */ UiAnimPlayer* unk_40;
    /* 0x44 */ char unk_44[0x18];
    /* 0x5C */ UiLayout* unk_5C[20]; // queue 5, order 2
    /* 0xAC */ char unk_AC[0x50];
    /* 0xFC */ Vec3f cellPositions[4][6]; // by row and column; slot 19 gives one
};

#endif
