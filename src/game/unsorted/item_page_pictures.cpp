/* armcc 5.04 b82 matched TU. */
/* The Map screen's page (Unk63C168). FUN_005f1378 (0x5F1378, NON_MATCHING): plays its closing animation, clears the
 * animation of the expansion or reduction button unless it is the closing one, and hides the other. FUN_005f1648
 * (0x5F1648): shows "item_set_base01" and "icon_sign_g", with "switch_sign_num_anim" at a frame, or hides them and
 * clears the animation. FUN_005f21b4 (0x5F21B4): shows the expansion button in place of the reduction button, with or
 * without the animation.
 * FUN_005f2320 (0x5F2320): the other way round. FUN_005f23fc (0x5F23FC): shows "item_set_base01" and its second
 * "icon_fairy_g", with "switch_fairy_color_anim" at frame 5, or hides "item_set_base01" and clears the animation.
 * FUN_005f2650 (0x5F2650): changes from the button shown to the other. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c168.h"
#include "grezzo/ui_layouts.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off: the game calls UiWidget_SetVisible and then returns (0x5F13D8, 0x5F1404), where armcc makes tail calls.
// Returning s32 would keep the calls, but no value is returned and the caller takes none (0x5933AC).
void FUN_005f1378(Unk63C168* self) {
    s32 index = (self->unk_2C0 == 2) ? 1 : 0;

    UiAnimPlayer_Play(self->inOutPlayer, self->outAnims[index], 0, 0.0f);
    if (self->unk_2DF) {
        if (self->expandButtonPlayer->anim != self->outExpansionButtonAnim) {
            UiAnimPlayer_SetAnim(self->expandButtonPlayer, NULL);
        }
        UiWidget_SetVisible(&self->reductionButton->place, false);
    } else {
        if (self->reductionButtonPlayer->anim != self->outReductionButtonAnim) {
            UiAnimPlayer_SetAnim(self->reductionButtonPlayer, NULL);
        }
        UiWidget_SetVisible(&self->expansionButton->place, false);
    }
}
#endif

void FUN_005f1648(Unk63C168* self, s32 frame) {
    if (frame >= 0) {
        UiWidget_SetVisible(&(UiLayout_FindWidget(self, "item_set_base01"))->place, true);
        self->unk_2C2 = 5;
        UiWidget_SetVisible(&self->icons[5]->place, true);
        UiAnimPlayer_SetAnim(self->switchSignNumPlayer, self->switchSignNumAnim);
        UiAnimPlayer_SetFrame(self->switchSignNumPlayer, frame);
    } else {
        UiWidget_SetVisible(&(UiLayout_FindWidget(self, "item_set_base01"))->place, false);
        self->unk_2C2 = 0xFFFF;
        UiWidget_SetVisible(&self->icons[5]->place, false);
        UiAnimPlayer_SetAnim(self->switchSignNumPlayer, NULL);
    }
}

void FUN_005f21b4(Unk63C168* self, s32 animate) {
    if (animate) {
        UiAnimPlayer_Play(self->expandButtonPlayer, self->inExpansionButtonAnim, 0, 0.0f);
        UiAnimPlayer_Play(self->reductionButtonPlayer, self->outReductionButtonAnim, 0, 0.0f);
    } else {
        UiWidget_SetVisible(&self->reductionButton->place, false);
        UiAnimPlayer_SetAnim(self->expandButtonPlayer, NULL);
        UiAnimPlayer_SetAnim(self->reductionButtonPlayer, NULL);
    }
    self->unk_2B8->SetState(0);
    self->unk_2BC->SetState(0);
    UiWidget_SetVisible(&self->expansionButton->place, true);
    self->unk_2DF = true;
}

void FUN_005f2320(Unk63C168* self, s32 animate) {
    if (animate) {
        UiAnimPlayer_Play(self->expandButtonPlayer, self->outExpansionButtonAnim, 0, 0.0f);
        UiAnimPlayer_Play(self->reductionButtonPlayer, self->inReductionButtonAnim, 0, 0.0f);
    } else {
        UiWidget_SetVisible(&self->expansionButton->place, false);
        UiAnimPlayer_SetAnim(self->expandButtonPlayer, NULL);
        UiAnimPlayer_SetAnim(self->reductionButtonPlayer, NULL);
    }
    self->unk_2B8->SetState(0);
    self->unk_2BC->SetState(0);
    UiWidget_SetVisible(&self->reductionButton->place, true);
    self->unk_2DF = false;
}

void FUN_005f23fc(Unk63C168* self, bool visible) {
    UiWidget_SetVisible(&(UiLayout_FindWidget(self, "item_set_base01"))->place, visible);
    if (visible) {
        self->unk_2C2 = 6;
        UiWidget_SetVisible(&self->icons[6]->place, true);
        UiAnimPlayer_SetAnim(self->switchFairyColorPlayer, self->switchFairyColorAnim);
        UiAnimPlayer_SetFrame(self->switchFairyColorPlayer, 5.0f);
    } else {
        self->unk_2C2 = 0xFFFF;
        UiAnimPlayer_SetAnim(self->switchFairyColorPlayer, NULL);
    }
}

void FUN_005f2650(Unk63C168* self, s32 animate) {
    if (self->unk_2DF) {
        FUN_005f2320(self, animate);
    } else {
        FUN_005f21b4(self, animate);
    }
}
}
