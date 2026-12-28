/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C328. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c328.h"
#include "grezzo/layout_names.h"

void Unk63C328::FUN_005f50d4(s32 arg) {
    UiWidget_SetMessage(this, widget, arg, 0, 1, 0, 0);
}

void Unk63C328::vfunc_20() {
}

void Unk63C328::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C328::~Unk63C328() {
    vfunc_0C();
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C328::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);
    const char* buttonNames[] = { D_00640048, D_00640050, D_00640060, D_00640058, D_00640040 };
    const char* animNames[] = { D_0064007C, D_00640090, D_006400B8, D_006400A4, D_00640068 };
    const char* playerNames[] = { D_006400DC, D_006400EC, D_0064010C, D_006400FC, D_006400CC };
    for (s32 i = 0; i < 5; i++) {
        buttons[i] = FUN_001598a0(this, buttonNames[i], 1);
        blinkAnims[i] = UiLayout_FindAnim(this, animNames[i]);
        buttonPlayers[i] = UiLayout_FindPlayer(this, playerNames[i]);
    }
    quitWidget = (UiWidget*)UiLayout_FindWidget(this, "btn_quit_g");
    musicWidget = (UiWidget*)UiLayout_FindWidget(this, "btn_music_g");
    quitButton = FUN_001598a0(this, "btn_quit_l", 1);
    musicButton = FUN_001598a0(this, "btn_music_l", 1);
    widget = UiLayout_FindWidget(this, "e_message_pane");
    inAnim = UiLayout_FindAnim(this, "in_menu_ocarina_anim");
    outAnim = UiLayout_FindAnim(this, "out_menu_ocarina_anim");
    switchFromAnim = UiLayout_FindAnim(this, "switch_screen_from_anim");
    switchToAnim = UiLayout_FindAnim(this, "switch_screen_to_anim");
    instrumentAnim = UiLayout_FindAnim(this, "switch_instrument_anim");
    player = (UiAnimPlayer*)UiLayout_FindPlayer(this, "main");
    instrumentPlayer = UiLayout_FindPlayer(this, "change_inst_image_player");
    UiAnimPlayer_SetAnim(instrumentPlayer, instrumentAnim);
}

extern "C" {

// 0x5F52BC: whether inAnim or switchFromAnim is playing.
bool FUN_005f52bc(Unk63C328* self) {
    UiAnimPlayer* player = self->player;

    return (player->anim == self->inAnim || player->anim == self->switchFromAnim) && player->playing;
}

// 0x5F532C: shows or hides the quit button.
void FUN_005f532c(Unk63C328* self, bool visible) {
    UiWidgetPlace_SetVisible(&self->quitWidget->place, visible);
}

// 0x5F55DC: shows or hides the music button.
void FUN_005f55dc(Unk63C328* self, bool visible) {
    UiWidgetPlace_SetVisible(&self->musicWidget->place, visible);
}

// 0x5F5230: shows the player's form's frame.
void FUN_005f5230(Unk63C328* self, s32 form) {
    switch (form) {
        case PLAYER_FORM_GORON:
            UiAnimPlayer_SetFrame(self->instrumentPlayer, 2.0f);
            break;
        case PLAYER_FORM_ZORA:
            UiAnimPlayer_SetFrame(self->instrumentPlayer, 3.0f);
            break;
        case PLAYER_FORM_DEKU:
            UiAnimPlayer_SetFrame(self->instrumentPlayer, 1.0f);
            break;
        case PLAYER_FORM_FIERCE_DEITY:
        case PLAYER_FORM_HUMAN:
            UiAnimPlayer_SetFrame(self->instrumentPlayer, 0.0f);
            break;
    }
}
}
