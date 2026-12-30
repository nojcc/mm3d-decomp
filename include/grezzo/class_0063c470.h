// The class whose vtable address point is 0x63C470 (header at 0x63C468). No assert string names it.
// It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C470_H
#define MM3D_CLASS_0063C470_H

#include "grezzo/class_0063c814.h"

struct Unk63C470 : Unk63C814 {
    Unk63C470();                    // 0x5F82B4
    virtual ~Unk63C470();           // [0] 0x5F82CC, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F7D3C
    virtual void vfunc_0C();        // [3] 0x5F82B0
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7); // [5] 0x5F7DD8
    virtual void vfunc_1C(void* arg); // [7] 0x5F80A0
    virtual void vfunc_20();          // [8] 0x5F7E80
    virtual void vfunc_28(s32 arg);   // [10] 0x5F7D94

    /* 0x170 */ void* songs[14]; // the layouts songWidgets stand for
    /* 0x1A8 */ void* quitButton;
    /* 0x1AC */ void* instrumentButton;
    /* 0x1B0 */ UiWidget* songWidgets[14];
    /* 0x1E8 */ UiWidget* songPositions[14];
    /* 0x220 */ UiWidget* widget;
    /* 0x224 */ UiAnimPlayer* player;
    /* 0x228 */ UiAnimPlayer* switchPlayer;
    /* 0x22C */ UiAnimPlayer* imagePlayer;
    /* 0x230 */ UiAnim* inAnim;
    /* 0x234 */ UiAnim* outAnim;
    /* 0x238 */ UiAnim* pressedAnim;
    /* 0x23C */ UiAnim* imageAnim;
};

extern "C" {
Vec3f* FUN_005f7dc8(Unk63C470* self, u8 song); // 0x5F7DC8: where the cursor goes for a song
bool FUN_005f7e84(Unk63C470* self, u8 song);   // 0x5F7E84: whether a song's widget is not clear
void FUN_005f7ed8(Unk63C470* self, s32 form);  // 0x5F7ED8: imagePlayer's frame for a PLAYER_FORM_*
}

#endif
