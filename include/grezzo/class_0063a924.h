// The class whose vtable address point is 0x63A924 (header at 0x63A91C). No assert string names it. A screen deriving
// from Unk63A8AC: its slots 2, 4, 6, 9, 10 and 11 call that class's. It holds two layouts and a layout animation
// player.
#ifndef MM3D_CLASS_0063A924_H
#define MM3D_CLASS_0063A924_H

#include "grezzo/class_0063a8ac.h"

struct Unk63A924 : Unk63A8AC {
    virtual ~Unk63A924();                    // [0] 0x5C3448
    void vfunc_08();                         // [2] 0x5C2B8C
    void vfunc_10();                         // [4] 0x5C33F8
    int vfunc_18(UiScreenContext* context);  // [6] 0x5C3134
    void DrawCursor();                       // [9] 0x5C2BEC
    void vfunc_28(UiScreenContext* context); // [10] 0x5C33FC
    int vfunc_2C(UiScreenContext* context);  // [11] 0x5C2CE4
    void vfunc_30(UiScreenContext* context); // [12] 0x5C2C40
    void vfunc_38(UiScreenContext* context); // [14] 0x5C2B90

    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ UiLayout* unk_28; // queue 5
    /* 0x2C */ UiLayout* unk_2C; // queue 4
    /* 0x30 */ char unk_30[0xC];
    /* 0x3C */ UiAnimPlayer* animPlayer;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ void* anim; // what vfunc_28 plays on animPlayer
};

#endif
