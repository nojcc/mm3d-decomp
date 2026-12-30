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
    /* 0x188 */ UiWidget* unk_188;  // "btn_slider_g"
    /* 0x18C */ UiWidget* unk_18C;  // "gauge_base5"
    /* 0x190 */ UiWidget* icons[7]; // "icon_map_g", "icon_compass_g" and on, the names at 0x61F5C0
    /* 0x1AC */ char unk_1AC[0x1C];
    /* 0x1C8 */ UiWidget* unk_1C8;         // "btn_place_name_g"
    /* 0x1CC */ UiWidget* unk_1CC;         // "touch_rect_l": FUN_0060ad38 tests a point against it and its children
    /* 0x1D0 */ UiWidget* expansionButton; // "btn_expansion_g"
    /* 0x1D4 */ UiWidget* reductionButton; // "btn_reduction_g"
    /* 0x1D8 */ UiWidget* unk_1D8;         // "item_set_base01"
    /* 0x1DC */ UiWidget* unk_1DC;         // "item_set_base00"
    /* 0x1E0 */ void* unk_1E0;             // vfunc_1C takes it and the next one from two of the widgets
    /* 0x1E4 */ void* unk_1E4;
    /* 0x1E8 */ char unk_1E8[0xC];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ char unk_1F8[0x10];
    /* 0x208 */ UiAnimPlayer* inOutPlayer;             // "inout_player"
    /* 0x20C */ UiAnimPlayer* placePlatePlayer;        // "place_plate_player"
    /* 0x210 */ UiAnimPlayer* switchFloorNoPlayers[5]; // "switch_floor_no%02d_player"
    /* 0x224 */ UiAnimPlayer* setLinkIconPlayer;       // "set_link_icon_player"
    /* 0x228 */ UiAnimPlayer* setBossIconPlayer;       // "set_boss_icon_player"
    /* 0x22C */ char unk_22C[0x14];
    /* 0x240 */ UiAnimPlayer* expandButtonPlayer;     // "expand_button_player"
    /* 0x244 */ UiAnimPlayer* reductionButtonPlayer;  // "reduction_button_player"
    /* 0x248 */ UiAnimPlayer* switchFairyColorPlayer; // "switch_fairy_color_player"
    /* 0x24C */ UiAnimPlayer* switchSignNumPlayer;    // "switch_sign_num_player"
    /* 0x250 */ UiAnimPlayer* mapInOutPlayer;         // "map_inout_player"
    /* 0x254 */ UiAnim* inAnims[2];                   // "in_menu_map_anim", "in_wing_song_anim"
    /* 0x25C */ UiAnim* outAnims[2];                  // "out_menu_map_anim", "out_wing_song_anim"
    /* 0x264 */ UiAnim* inTouchDirectAnim;            // "in_touch_direct_anim"
    /* 0x268 */ UiAnim* outTouchDirectAnim;           // "out_touch_direct_anim"
    /* 0x26C */ UiAnim* switchDispFPosAnims[5];       // "switch_disp_f_pos%02d_anim", number 4 first (0x5F1C44)
    /* 0x280 */ char unk_280[0x14];
    /* 0x294 */ UiAnim* inExpansionButtonAnim;     // "in_btn_expansion_anim"
    /* 0x298 */ UiAnim* outExpansionButtonAnim;    // "out_btn_expansion_anim"
    /* 0x29C */ UiAnim* inReductionButtonAnim;     // "in_btn_reduction_anim"
    /* 0x2A0 */ UiAnim* outReductionButtonAnim;    // "out_btn_reduction_anim"
    /* 0x2A4 */ UiAnim* switchFairyColorAnim;      // "switch_fairy_color_anim"
    /* 0x2A8 */ UiAnim* switchSignNumAnim;         // "switch_sign_num_anim"
    /* 0x2AC */ UiAnim* switchPlacePlateColorAnim; // "switch_place_plate_color_anim"
    /* 0x2B0 */ char unk_2B0[0x8];
    /* 0x2B8 */ UiStateLayout* unk_2B8; // "btn_expand_l"
    /* 0x2BC */ UiStateLayout* unk_2BC; // "btn_reduction_l"
    /* 0x2C0 */ u8 unk_2C0;             // 1 to start with
    /* 0x2C1 */ u8 unk_2C1;
    /* 0x2C2 */ u16 unk_2C2; // an index in icons (0x5F1670, 0x5F2428), or 0xFFFF
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8; // FUN_005f0b38's index, kept
    /* 0x2CC */ s32 unk_2CC; // FUN_005f03c4's index, kept
    /* 0x2D0 */ s32 unk_2D0; // FUN_005f04f0's count
    /* 0x2D4 */ s32 unk_2D4; // and its offset
    /* 0x2D8 */ u8 unk_2D8[5];
    /* 0x2DD */ bool unk_2DD;
    /* 0x2DE */ u8 unk_2DE; // 1 at 0x5F1FF4; FUN_005f03c4 tests it
    /* 0x2DF */ u8 unk_2DF; // the expansion button is the one shown, not the reduction button
};

extern "C" {
UiWidget* FUN_005f0238(Unk63C168* self, f32 x, f32 y); // 0x5F0238: the widget the point is in, or NULL
// 0x5F03C4: sets the boss icon's frame from the index, or hides it. It stays still if the index is unk_2C4.
void FUN_005f03c4(Unk63C168* self, s32 index);
void FUN_005f0b38(Unk63C168* self, s32 index);    // 0x5F0B38: the same for the player's icon, for an index under 5
void FUN_005f1748(Unk63C168* self, u16 value);    // 0x5F1748
void FUN_005f1378(Unk63C168* self);               // 0x5F1378: plays outAnims
void FUN_005f1648(Unk63C168* self, s32 frame);    // 0x5F1648
void FUN_005f21b4(Unk63C168* self, s32 animate);  // 0x5F21B4: the expansion button in place of the reduction one
void FUN_005f2320(Unk63C168* self, s32 animate);  // 0x5F2320: the other way round
void FUN_005f23fc(Unk63C168* self, bool visible); // 0x5F23FC
void FUN_005f2650(Unk63C168* self, s32 animate);  // 0x5F2650: whichever of the two is due
void FUN_005f1830(Unk63C168* self);               // 0x5F1830: plays inTouchDirectAnim on mapInOutPlayer
void FUN_005f226c(Unk63C168* self);               // 0x5F226C: plays outTouchDirectAnim on mapInOutPlayer
bool FUN_0060ad38(Unk63C168* self, f32 x, f32 y); // 0x60AD38: whether the point is in unk_1CC
}

// The slot of widgets[] that index 0 takes, which FUN_005f03c4 and FUN_005f0b38 work out (0x5F0454, 0x5F0B98). The game
// has it at 0x5F0518, 0x5F0634, 0x5F0C9C, 0x5F0D1C, 0x5F1034, 0x5F14A8 and 0x5F1578 too.
static inline s32 Unk63C168_GetFirstSlot(Unk63C168* self) {
    s32 slot = self->unk_2D4 + 2;

    if (self->unk_2D0 >= 4) {
        if (self->unk_2D0 + self->unk_2D4 < 3) {
            if (self->unk_2D4 <= -3) {
                slot = 0;
            }
        } else if (self->unk_2D4 > -3) {
            slot = 5 - self->unk_2D0;
        } else {
            slot = 0;
        }
    }
    return slot;
}

#endif
