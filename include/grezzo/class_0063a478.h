// The class whose vtable address point is 0x63A478 (header at 0x63A470). No assert string names it. A screen part
// with the first 13 slots of Unk63A0DC's (slot 9 draws, slot 11 says when it is done) and three layouts.
#ifndef MM3D_CLASS_0063A478_H
#define MM3D_CLASS_0063A478_H

#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/ui_layouts.h"

struct Unk63A478 {
    virtual ~Unk63A478();                            // [0] 0x5B62B0; [1] (deleting) is 0
    virtual void vfunc_08();                         // [2] 0x5B59E8
    virtual void vfunc_0C();                         // [3] 0
    virtual void vfunc_10();                         // [4] 0x5B62AC
    virtual void vfunc_14();                         // [5] 0
    virtual int vfunc_18(UiScreenContext* context);  // [6] 0x5B5DC0
    virtual void Init(UiScreenContext* context);     // [7] 0x5B5B5C
    virtual void Update(UiScreenContext* context);   // [8] 0x5B5DC8
    virtual void DrawCursor();                       // [9] 0x5B59EC
    virtual void vfunc_28(UiScreenContext* context); // [10] 0x5F43BC
    virtual int vfunc_2C(UiScreenContext* context);  // [11] 0x5B5ACC
    virtual void vfunc_30(UiScreenContext* context); // [12] 0x5B5A5C

    /* 0x04 */ char unk_04[0x8]; // Init gives its address to unk_10's three at +0x194
    /* 0x0C */ UiLayout* unk_0C; // queue 2
    /* 0x10 */ UiLayout* unk_10; // queue 5; vfunc_30 destroys it
    /* 0x14 */ UiLayout* unk_14; // queue 4
    /* 0x18 */ u8 unk_18;
};

#endif
