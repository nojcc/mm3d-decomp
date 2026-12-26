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

    void FUN_005be884(s16 value); // 0x5BE884: shows a value of up to three digits
    // 0x5BE7EC: steps the layouts, and every 30 calls moves unk_4C to the next set bit of mask
    void FUN_005be7ec(UiScreenContext* context, f32 step);

    ItemIcon* GetIcon(u32 index) {
        return buttons[index]->icon;
    }

    /* 0x004 */ UiLayout* touchBackground; // queue 4
    /* 0x008 */ UiLayout* unk_08;          // queue 5
    /* 0x00C */ UiWidget* widgets[8];      // vfunc_28 hides them all
    /* 0x02C */ char unk_02C[0x4];
    /* 0x030 */ UiAnimPlayer* unk_30;
    /* 0x034 */ char unk_034[0x4];
    /* 0x038 */ void* unk_38; // what vfunc_28 plays on unk_30
    /* 0x03C */ char unk_03C[0x10];
    /* 0x04C */ UiAnimPlayer* unk_4C;
    /* 0x050 */ UiLayout* digits[3]; // ones, tens, hundreds
    /* 0x05C */ char unk_05C[0x10];
    /* 0x06C */ ItemIconButton* buttons[20];
    /* 0x0BC */ char unk_0BC[0x50];
    /* 0x10C */ uint8_t unk_10C;
    /* 0x10D */ uint8_t unk_10D; // vfunc_28 plays sfx 0x100076D while it is set
    /* 0x10E */ char unk_10E[0x2];
    /* 0x110 */ uint8_t countPeriod; // while unk_10C is set, the buttons' counts fall by 1 in this many updates
    /* 0x111 */ uint8_t countTimer;
    /* 0x112 */ char unk_112[0x1];
    /* 0x113 */ uint8_t valuePeriod; // and value by valueStep in this many
    /* 0x114 */ uint8_t valueTimer;
    /* 0x115 */ uint8_t valueStep;
    /* 0x116 */ uint8_t unk_116; // 1 once Update has started its message
    /* 0x117 */ uint8_t timer;
    /* 0x118 */ uint16_t mask; // bits 0 to 4: the frames of unk_4C to step through
    /* 0x11A */ int16_t value; // what digits show
};

extern "C" {
void FUN_001582d8(UiLayout* digit, u8 color);       // 0x1582D8: a digit's color, ITEM_ICON_COUNT_*
void FUN_001b6b2c(UiLayout* digit, s32 value);      // 0x1B6B2C: a digit's value
bool FUN_001758a4(ObjectContext* objectCtx);        // 0x1758A4: whether every object is loaded (z_scene.cpp)
void FUN_006069f4(MessageWindow* window, s32 arg1); // 0x6069F4: starts the text 0x1B8A or 0x1BAE
}

#endif
