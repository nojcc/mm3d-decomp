// The class whose vtable address point is 0x63A478 (header at 0x63A470). No assert string names it. A screen part
// with the first 13 slots of Unk63A0DC's (slot 9 draws, slot 11 says when it is done) and three layouts.
#ifndef MM3D_CLASS_0063A478_H
#define MM3D_CLASS_0063A478_H

#include "grezzo/button_listener.h"
#include "grezzo/ui_layouts.h"

struct Unk63A478 : Unk63A054, UiButtonListener {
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
    // The second vtable (0x63A4C4).
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);            // [0] 0x616540
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context); // [1] 0x6163EC
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                          UiScreenContext* context); // [2] 0x616468

    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ UiLayout* unk_0C; // queue 2
    /* 0x10 */ UiLayout*
        unk_10; // queue 5; vfunc_30 destroys it. Init gives this listener to its three buttons (+0x194)
    /* 0x14 */ UiLayout* unk_14; // queue 4
    /* 0x18 */ u8 unk_18;
};

#endif
