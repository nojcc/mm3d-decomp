// The class whose vtable address point is 0x63C328 (header at 0x63C320). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C328_H
#define MM3D_CLASS_0063C328_H

#include "grezzo/class_0063c814.h"

struct Unk63C328 : Unk63C814 {
    Unk63C328();                    // 0x5F567C
    virtual ~Unk63C328();           // [0] 0x5F5694, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F507C
    virtual void vfunc_0C();        // [3] 0x5F5678
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7);   // [5] 0x5F5108
    virtual void vfunc_1C(void* arg);   // [7] 0x5F53A4
    virtual void vfunc_20();            // [8] 0x5F51E4
    virtual void FUN_005f50d4(s32 arg); // [10] 0x5F50D4

    /* 0x170 */ UiLayout* buttons[5]; // L, R, Y, X and A
    /* 0x184 */ UiLayout* quitButton;
    /* 0x188 */ UiLayout* musicButton;
    /* 0x18C */ UiWidget* widget;
    /* 0x190 */ UiWidget* quitWidget;
    /* 0x194 */ UiWidget* musicWidget;
    /* 0x198 */ UiAnimPlayer* player;
    /* 0x19C */ UiAnimPlayer* instrumentPlayer;
    /* 0x1A0 */ UiAnimPlayer* buttonPlayers[5];
    /* 0x1B4 */ UiAnim* inAnim;
    /* 0x1B8 */ UiAnim* outAnim;
    /* 0x1BC */ UiAnim* switchFromAnim;
    /* 0x1C0 */ UiAnim* switchToAnim;
    /* 0x1C4 */ UiAnim* instrumentAnim;
    /* 0x1C8 */ UiAnim* blinkAnims[5];
};

extern "C" {
s32 FUN_00143764(Unk63C328* self); // 0x143764: whether its player is playing inAnim
bool FUN_005f52bc(Unk63C328* self);
void FUN_005f532c(Unk63C328* self, bool visible);
void FUN_005f55dc(Unk63C328* self, bool visible);
void FUN_005f5230(Unk63C328* self, s32 form); // 0x5F5230: instrumentPlayer's frame for a PLAYER_FORM_*
}

#endif
