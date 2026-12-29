/* armcc 5.04 b82 matched TU. */
/* UiDialogLayout, the class at vtable 0x63CA20 (include/grezzo/class_0063ca20.h): the touch screen's prompts. No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its key
 * function, slot 0, is not defined here, so this file does not emit the vtable. vfunc_20 clears the widgets, players
 * and animations slot 7 finds by name, and the fields after them. */
#include "grezzo/class_0063ca20.h"

void UiDialogLayout::vfunc_20() {
    s32 i;

    for (i = 0; i < 6; i++) {
        buttons[i] = NULL;
    }
    for (i = 0; i < 3; i++) {
        players[i] = NULL;
    }
    for (i = 0; i < 22; i++) {
        anims[i] = NULL;
    }
    unk_214 = 0;
    unk_215 = 0;
    unk_178 = NULL;
    touchRect = NULL;
    cursor = NULL;
    unk_174 = 0;
    unk_175 = 0;
    unk_176 = 0;
    unk_200 = NULL;
    unk_204 = 0;
    unk_208 = 0;
    unk_20C = 0;
    unk_210 = 0.0f;
    unk_216 = 0;
    unk_217 = 0;
}

#ifdef NON_MATCHING
// 13 words off. It matches with the handler set through a setter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void UiDialogLayout::vfunc_1C(void* arg) {
    s32 i;

    Unk63C814::vfunc_1C(arg);
    for (i = 0; i < 6; i++) {
        buttons[i] = (UiStateLayout*)(UiLayout_FindWidget(this, D_006564D8[i]))->layout;
        buttons[i]->listener = this;
    }
    for (i = 0; i < 3; i++) {
        players[i] = UiLayout_FindPlayer(this, D_006564F0[i]);
    }
    for (i = 0; i < 22; i++) {
        anims[i] = UiLayout_FindAnim(this, D_006564FC[i]);
    }
    unk_214 = 0;
    unk_215 = 0;
    unk_178 = FUN_0012cae0(this, "e_message");
    touchRect = UiLayout_FindWidget(this, "window_touch_rect_n");
    cursor = UiLayout_FindWidget(this, "cursor_g");
    UiAnimPlayer_Play(players[0], anims[0], 0, 0.0f);
    FUN_00161958(players[0]);
    UiAnimPlayer_Play(players[2], anims[8], 1, 0.0f);
    unk_174 = 0;
    unk_175 = 0;
    unk_176 = 0;
    unk_200 = NULL;
    unk_204 = D_0061EEC8;
    unk_208 = 0;
    unk_20C = 0;
    unk_210 = 0.0f;
    unk_216 = 0;
    unk_217 = 0;
    unk_218 = 0;
}
#endif

extern "C" void FUN_005ff5e4(UiDialogLayout* self, s32 toEnd) {
    UiAnimPlayer* player = self->players[1];
    UiWidgetPlace* place = &self->cursor->place;

    UiWidgetPlace_SetVisible(place, self->unk_204 >= 2);
    if (self->unk_204 >= 2) {
        if (self->unk_208 == 1) {
            UiAnimPlayer_Play(player, self->anims[6], 0, 0.0f);
        } else {
            UiAnimPlayer_Play(player, self->anims[7], 0, 0.0f);
        }
        if (toEnd) {
            UiAnimPlayer_SetFrame(player, FUN_001c667c(player));
        }
    }
}

// Whether nothing is held on the pad or was just let go.
static inline bool IsPadIdle(PlayState* play) {
    return play->state.input[0].buttonsHeld == 0 && play->state.input[0].buttonsReleased == 0;
}

bool UiDialogLayout::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    if (unk_210 > 0.0f || !IsPadIdle(unk_200) || unk_176) {
        return false;
    }
    // Read before arg3 is tested (0x614CB4).
    UiStateLayout* held = GetHeldButton();
    if (arg3 && held == button && unk_200 != NULL) {
        button->SetState(2);
        return true;
    }
    return false;
}
