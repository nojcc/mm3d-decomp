// The class whose vtable address point is 0x63A650 (header at 0x63A648). No assert string names it. A screen deriving
// from Unk63A8AC with the shape of Unk63A5D0: a layout at +0x28, two layout animation players and up to 24 more
// layouts.
#ifndef MM3D_CLASS_0063A650_H
#define MM3D_CLASS_0063A650_H

#include "grezzo/class_0063a8ac.h"

struct Unk63A650 : Unk63A8AC {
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
    // 0x60A8FC: whether a mask's cell is lit: not for a transformation mask, nor, with a mask on, for the item
    // of the button pressed last
    bool FUN_0060a8fc(UiScreenContext* context, u8 item);

    /* 0x24 */ char unk_24[0x4];
    /* 0x28 */ UiLayout* unk_28; // queue 5, order 1
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ UiAnimPlayer* unk_30;
    /* 0x34 */ char unk_34[0x4];
    /* 0x38 */ UiAnim* unk_38; // what vfunc_28 plays on unk_30
    /* 0x3C */ UiAnimPlayer* unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ UiAnim* unk_44; // what vfunc_28 plays on unk_3C, unless it is playing it already
    /* 0x48 */ char unk_48[0x8];
    /* 0x50 */ UiLayout* unk_50[24]; // queue 5, order 2
    /* 0xB0 */ char unk_B0[0x60];
    /* 0x110 */ Vec3f cellPositions[4][7]; // by row and column; slot 19 gives one
};

#endif
