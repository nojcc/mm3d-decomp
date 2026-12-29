// The class whose vtable address point is 0x63C3BC (header at 0x63C3B4). No assert string names
// it. It derives from the class at 0x63C814: its destructor ends by calling that one's (0x5FD894).
#ifndef MM3D_CLASS_0063C3BC_H
#define MM3D_CLASS_0063C3BC_H

#include "grezzo/class_0063c814.h"

struct Unk63C3BC : Unk63C814 {
    Unk63C3BC();                               // 0x5F6B98
    virtual ~Unk63C3BC();                      // [0] 0x5F6BD0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);            // [2] 0x5F5880
    virtual void vfunc_0C();                   // [3] 0x5F6B94
    virtual void vfunc_1C(void* arg);          // [7] 0x5F6460
    virtual void vfunc_20();                   // [8] 0x5F5AE8
    virtual void vfunc_28(s32 index, s32 arg); // [10] 0x5F598C

    /* 0x170 */ UiWidget* slots[4];
    /* 0x180 */ char unk_180[0x10];
    /* 0x190 */ ItemIcon* unk_190; // the layout of the widget "item_icon_l"
    /* 0x194 */ char unk_194[0x4];
    /* 0x198 */ UiAnimPlayer* unk_198; // the player "day_base_anim"
    /* 0x19C */ UiAnimPlayer* unk_19C; // the player "item_set_anim_player"
    /* 0x1A0 */ char unk_1A0[0x2C];
    /* 0x1CC */ struct Unk5F6B48* unk_1CC; // FUN_005f6b48 reads its byte at +8
    /* 0x1D0 */ char unk_1D0[0x4];
    /* 0x1D4 */ UiAnim* unk_1D4; // the animation "day_set_anim"
    /* 0x1D8 */ char unk_1D8[0xC];
    /* 0x1E4 */ UiAnim* unk_1E4; // the animation "in_chr_seet_anim"
    /* 0x1E8 */ char unk_1E8[0x48];
    /* 0x230 */ UiWidget* unk_230;
    /* 0x234 */ char unk_234[0x4];
    /* 0x238 */ UiLayout* layout;
    /* 0x23C */ UiWidget* widget;
    /* 0x240 */ UiWidget* unk_240; // the widget "sche_base_anim"
    /* 0x244 */ UiWidget* unk_244; // the widget "char_seal_g"
    /* 0x248 */ UiWidget* unk_248; // the widget "current_time01"
    /* 0x24C */ char unk_24C[0x14];
    /* 0x260 */ u8 unk_260;
};

extern "C" {
void FUN_005f5b78(Unk63C3BC* self, s32 frame); // 0x5F5B78: sets the frame of unk_19C
UiLayout* FUN_005f622c(Unk63C3BC* self);       // 0x5F622C: the layout widget stands for
f32 FUN_006111bc(Unk63C3BC* self);             // 0x6111BC: the x of unk_240's second place block
void FUN_005f6264(Unk63C3BC* self, UiLayout* layout, s32 num, s32 iconFrame); // 0x5F6264
}

#endif
