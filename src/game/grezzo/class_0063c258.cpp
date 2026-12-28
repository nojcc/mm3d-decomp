/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C258. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv).
 * FUN_005f37d8, FUN_005f37f0, FUN_005f3be8, FUN_005f3c1c and FUN_005f3c34 are written from the game's code. */
#include "grezzo/class_0063c258.h"

void Unk63C258::vfunc_0C() {
}

Unk63C258::~Unk63C258() {
    vfunc_0C();
}

void Unk63C258::vfunc_20() {
}

void Unk63C258::vfunc_1C(void* arg) {
    const char* names[] = { "disp_text_whole", "disp_text_detail" };
    s32 i;

    Unk63C814::vfunc_1C(arg);
    placeNamePane = UiLayout_FindWidget(this, "place_name_pane");
    mulPlaceNamePane = UiLayout_FindWidget(this, "mul_place_name_pane");
    placeNameData = ((UiWidget*)UiLayout_FindWidget(this, "place_name_data_pane"))->layout;
    placeNameBase = UiLayout_FindWidget(this, "place_name_base");
    placeNameG = UiLayout_FindWidget(this, "place_name_g");
    FUN_005f35b0(this, 0);
    for (i = 0; i < 2; i++) {
        texts[i] = UiLayout_FindWidget(this, names[i]);
    }
    warpSelect = UiLayout_FindWidget(this, "disp_warp_select");
    blackboard = UiLayout_FindWidget(this, "blackboard_g");
    player = (UiAnimPlayer*)UiLayout_FindPlayer(this, "main");
    detailMaskAnim = UiLayout_FindAnim(this, "map_detail_mask_anim");
    wholeMaskAnim = UiLayout_FindAnim(this, "map_whole_mask_anim");
    UiAnimPlayer_SetAnim(player, detailMaskAnim);
    inOutPlayer = UiLayout_FindPlayer(this, "in_out_anim_player");
    inAnim = UiLayout_FindAnim(this, "in_wmap_hud_anim");
    outAnim = UiLayout_FindAnim(this, "out_wmap_hud_anim");
    blackPlayer = UiLayout_FindPlayer(this, "black_anim_player");
    inBlackboardAnim = UiLayout_FindAnim(this, "in_blackbord_anim");
    outBlackboardAnim = UiLayout_FindAnim(this, "out_blackbord_anim");
    UiAnimPlayer_Play(blackPlayer, outBlackboardAnim, 0, ((UiAnim*)outBlackboardAnim)->frameCount);
    FUN_005f350c(this, 0, 0);
    unk_171 = true;
}

extern "C" {

f32 FUN_001c6674(Unk63C258* self) {
    return FUN_001c667c(self->player);
}

f32 FUN_005f3bdc(Unk63C258* self) {
    return self->player->frame;
}

void FUN_005f37d8(Unk63C258* self) {
    UiAnimPlayer_Play(self->inOutPlayer, self->inAnim, 0, 0.0f);
}

void FUN_005f37f0(Unk63C258* self) {
    UiAnimPlayer_Play(self->inOutPlayer, self->outAnim, 0, 0.0f);
}

void FUN_005f3be8(Unk63C258* self) {
    UiAnimPlayer_Play(self->blackPlayer, self->inBlackboardAnim, 0, 0.0f);
}

void FUN_005f3c1c(Unk63C258* self) {
    UiAnimPlayer_Play(self->blackPlayer, self->outBlackboardAnim, 0, 0.0f);
}

bool FUN_005f3c34(Unk63C258* self) {
    return ((UiAnimPlayer*)self->blackPlayer)->anim == self->inBlackboardAnim &&
           ((UiAnimPlayer*)self->blackPlayer)->playing;
}
}
