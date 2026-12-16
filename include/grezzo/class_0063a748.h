// The class whose vtable address point is 0x63A748 (header at 0x63A740). No assert string names it. A screen with
// the first 13 slots of Unk63A0DC's (slot 9 draws, slot 11 says when it is done) but not deriving from it: its
// destructor (0x5BFA14) is empty and it has no slots past 12.
#ifndef MM3D_CLASS_0063A748_H
#define MM3D_CLASS_0063A748_H

#include "global.h"

struct Unk63A748 {
    virtual ~Unk63A748();                            // [0] 0x5BFA14; [1] (deleting) is 0
    virtual void vfunc_08();                         // [2] 0x5BE688
    virtual void vfunc_0C();                         // [3] 0
    virtual void vfunc_10();                         // [4] 0x5BF980
    virtual void vfunc_14();                         // [5] 0
    virtual int vfunc_18(UiScreenContext* context);  // [6] 0x5BF7F8
    virtual void Init(UiScreenContext* context);     // [7] 0x5BECAC
    virtual void Update(UiScreenContext* context);   // [8] 0x5BF800
    virtual void DrawCursor();                       // [9] 0x5BEBE0
    virtual void vfunc_28(UiScreenContext* context); // [10] 0x5BF984
    virtual int vfunc_2C(UiScreenContext* context);  // [11] 0x5BEC80
    virtual void vfunc_30(UiScreenContext* context); // [12] 0x5BEC14

    void FUN_005be7ec(f32 step); // steps the layouts, and every 30 calls moves animPlayer to the next set bit of mask

    /* 0x004 */ UiLayout* touchBackground; // queue 4
    /* 0x008 */ UiLayout* unk_08;          // queue 5
    /* 0x00C */ UiWidget* widgets[8];      // vfunc_28 hides them all
    /* 0x02C */ char unk_02C[0x4];
    /* 0x030 */ UiAnimPlayer* unk_30;
    /* 0x034 */ char unk_034[0x4];
    /* 0x038 */ void* unk_38; // what vfunc_28 plays on unk_30
    /* 0x03C */ char unk_03C[0x10];
    /* 0x04C */ UiAnimPlayer* unk_4C;
    /* 0x050 */ char unk_050[0xBC];
    /* 0x10C */ uint8_t unk_10C;
    /* 0x10D */ uint8_t unk_10D; // vfunc_28 plays sfx 0x100076D while it is set
    /* 0x10E */ char unk_10E[0x9];
    /* 0x117 */ uint8_t timer;
    /* 0x118 */ uint16_t mask; // bits 0 to 4: the frames of unk_4C to step through
};

#endif
