// The class whose vtable address point is 0x63C168 (header at 0x63C160). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C168_H
#define MM3D_CLASS_0063C168_H

#include "grezzo/class_0063c814.h"

struct Unk63C168 : Unk63C814 {
    Unk63C168();                    // 0x5F2900
    virtual ~Unk63C168();           // [0] 0x5F2940, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5F0098
    virtual void vfunc_0C();        // [3] 0x5FD854: a tail call to the base's slot 3
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7); // [5] 0x5F0970
    virtual void vfunc_1C(void* arg); // [7] 0x5F1864
    virtual void vfunc_20();          // [8] 0x5F0A78

    /* 0x170 */ char unk_170[0x4];
    /* 0x174 */ UiWidget* widgets[5];
    /* 0x188 */ UiWidget* unk_188; // "btn_slider_g"
    /* 0x18C */ char unk_18C[0x40];
    /* 0x1CC */ UiWidget* unk_1CC; // "touch_rect_l": FUN_0060ad38 tests a point against it and its children
    /* 0x1D0 */ char unk_1D0[0x10];
    /* 0x1E0 */ void* unk_1E0; // vfunc_1C takes it and the next one from two of the widgets
    /* 0x1E4 */ void* unk_1E4;
    /* 0x1E8 */ char unk_1E8[0xC];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ char unk_1F8[0x10];
    /* 0x208 */ UiAnimPlayer* inOutPlayer;      // "inout_player"
    /* 0x20C */ UiAnimPlayer* placePlatePlayer; // "place_plate_player"
    /* 0x210 */ char unk_210[0x40];
    /* 0x250 */ UiAnimPlayer* mapInOutPlayer; // "map_inout_player"
    /* 0x254 */ UiAnim* inAnims[2];           // "in_menu_map_anim", "in_wing_song_anim"
    /* 0x25C */ UiAnim* outAnims[2];          // "out_menu_map_anim", "out_wing_song_anim"
    /* 0x264 */ UiAnim* inTouchDirectAnim;    // "in_touch_direct_anim"
    /* 0x268 */ UiAnim* outTouchDirectAnim;   // "out_touch_direct_anim"
    /* 0x26C */ char unk_26C[0x40];
    /* 0x2AC */ UiAnim* switchPlacePlateColorAnim; // "switch_place_plate_color_anim"
    /* 0x2B0 */ char unk_2B0[0x10];
    /* 0x2C0 */ u8 unk_2C0; // 1 to start with
    /* 0x2C1 */ u8 unk_2C1;
    /* 0x2C2 */ u16 unk_2C2;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ char unk_2C8[0x8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 unk_2D8[5];
    /* 0x2DD */ bool unk_2DD;
};

extern "C" {
void FUN_005f1748(Unk63C168* self, u16 value);    // 0x5F1748
void FUN_005f1830(Unk63C168* self);               // 0x5F1830: plays inTouchDirectAnim on mapInOutPlayer
void FUN_005f226c(Unk63C168* self);               // 0x5F226C: plays outTouchDirectAnim on mapInOutPlayer
bool FUN_0060ad38(Unk63C168* self, f32 x, f32 y); // 0x60AD38: whether the point is in unk_1CC
}

#endif
