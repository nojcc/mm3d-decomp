/* armcc 5.04 b82 matched TU. */
/* FUN_005f1378 (0x5F1378): plays its opening animation and hides the page button it does not need. FUN_005f1648
 * (0x5F1648): shows its picture at a frame, or hides it. FUN_005f21b4 (0x5F21B4): turns to its second page, with or
 * without the animation. FUN_005f2320 (0x5F2320): turns to its first page, with or without the animation.
 * FUN_005f23fc (0x5F23FC): shows its picture at frame 5, or hides it. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"
#include "grezzo/ui_layouts.h"
#include "grezzo/class_0063c814.h"

struct Unk5F1378Part {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28(s32 arg0);
};
typedef struct Unk5F1378 {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ char unk_170[0x34];
    /* 0x1A4 */ UiWidget* unk_1A4;
    /* 0x1A8 */ UiWidget* unk_1A8;
    /* 0x1AC */ char unk_1AC[0x24];
    /* 0x1D0 */ UiWidget* unk_1D0;
    /* 0x1D4 */ UiWidget* unk_1D4;
    /* 0x1D8 */ char unk_1D8[0x30];
    /* 0x208 */ UiAnimPlayer* unk_208;
    /* 0x20C */ char unk_20C[0x24];
    /* 0x230 */ UiAnimPlayer* unk_230;
    /* 0x234 */ UiAnimPlayer* unk_234;
    /* 0x238 */ UiAnimPlayer* unk_238;
    /* 0x23C */ char unk_23C[0x4];
    /* 0x240 */ UiAnimPlayer* unk_240;
    /* 0x244 */ UiAnimPlayer* unk_244;
    /* 0x248 */ UiAnimPlayer* unk_248;
    /* 0x24C */ UiAnimPlayer* unk_24C;
    /* 0x250 */ char unk_250[0xC];
    /* 0x25C */ UiAnim* unk_25C[2];
    /* 0x264 */ char unk_264[0x30];
    /* 0x294 */ UiAnim* unk_294;
    /* 0x298 */ UiAnim* unk_298;
    /* 0x29C */ UiAnim* unk_29C;
    /* 0x2A0 */ UiAnim* unk_2A0;
    /* 0x2A4 */ UiAnim* unk_2A4;
    /* 0x2A8 */ UiAnim* unk_2A8;
    /* 0x2AC */ char unk_2AC[0xC];
    /* 0x2B8 */ Unk5F1378Part* unk_2B8;
    /* 0x2BC */ Unk5F1378Part* unk_2BC;
    /* 0x2C0 */ u8 unk_2C0;
    /* 0x2C1 */ char unk_2C1[0x1];
    /* 0x2C2 */ s16 unk_2C2;
    /* 0x2C4 */ char unk_2C4[0x1A];
    /* 0x2DE */ u8 unk_2DE;
    /* 0x2DF */ u8 unk_2DF;
} Unk5F1378;

extern "C" {

s32 FUN_005f1378(Unk5F1378* self) {
    s32 index = (self->unk_2C0 == 2) ? 1 : 0;

    UiAnimPlayer_Play(self->unk_208, self->unk_25C[index], 0, 0.0f);
    if (self->unk_2DF) {
        if (self->unk_240->anim != self->unk_298) {
            UiAnimPlayer_SetAnim(self->unk_240, NULL);
        }
        UiWidget_SetVisible(&self->unk_1D4->place, false);
    } else {
        if (self->unk_244->anim != self->unk_2A0) {
            UiAnimPlayer_SetAnim(self->unk_244, NULL);
        }
        UiWidget_SetVisible(&self->unk_1D0->place, false);
    }
}

void FUN_005f1648(Unk5F1378* self, s32 frame) {
    if (frame >= 0) {
        UiWidget_SetVisible(&((UiWidget*)UiLayout_FindWidget(self, "item_set_base01"))->place, true);
        self->unk_2C2 = 5;
        UiWidget_SetVisible(&self->unk_1A4->place, true);
        UiAnimPlayer_SetAnim(self->unk_24C, self->unk_2A8);
        UiAnimPlayer_SetFrame(self->unk_24C, frame);
    } else {
        UiWidget_SetVisible(&((UiWidget*)UiLayout_FindWidget(self, "item_set_base01"))->place, false);
        self->unk_2C2 = -1;
        UiWidget_SetVisible(&self->unk_1A4->place, false);
        UiAnimPlayer_SetAnim(self->unk_24C, NULL);
    }
}

void FUN_005f21b4(Unk5F1378* self, s32 animate) {
    if (animate) {
        UiAnimPlayer_Play(self->unk_240, self->unk_294, 0, 0.0f);
        UiAnimPlayer_Play(self->unk_244, self->unk_2A0, 0, 0.0f);
    } else {
        UiWidget_SetVisible(&self->unk_1D4->place, false);
        UiAnimPlayer_SetAnim(self->unk_240, NULL);
        UiAnimPlayer_SetAnim(self->unk_244, NULL);
    }
    self->unk_2B8->vfunc_28(0);
    self->unk_2BC->vfunc_28(0);
    UiWidget_SetVisible(&self->unk_1D0->place, true);
    self->unk_2DF = true;
}

void FUN_005f2320(Unk5F1378* self, s32 animate) {
    if (animate) {
        UiAnimPlayer_Play(self->unk_240, self->unk_298, 0, 0.0f);
        UiAnimPlayer_Play(self->unk_244, self->unk_29C, 0, 0.0f);
    } else {
        UiWidget_SetVisible(&self->unk_1D0->place, false);
        UiAnimPlayer_SetAnim(self->unk_240, NULL);
        UiAnimPlayer_SetAnim(self->unk_244, NULL);
    }
    self->unk_2B8->vfunc_28(0);
    self->unk_2BC->vfunc_28(0);
    UiWidget_SetVisible(&self->unk_1D4->place, true);
    self->unk_2DF = false;
}

void FUN_005f23fc(Unk5F1378* self, bool visible) {
    UiWidget_SetVisible(&((UiWidget*)UiLayout_FindWidget(self, "item_set_base01"))->place, visible);
    if (visible) {
        self->unk_2C2 = 6;
        UiWidget_SetVisible(&self->unk_1A8->place, true);
        UiAnimPlayer_SetAnim(self->unk_248, self->unk_2A4);
        UiAnimPlayer_SetFrame(self->unk_248, 5.0f);
    } else {
        self->unk_2C2 = -1;
        UiAnimPlayer_SetAnim(self->unk_248, NULL);
    }
}
}
