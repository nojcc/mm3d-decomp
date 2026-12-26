/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A924 (include/grezzo/class_0063a924.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a924.h"

void Unk63A924::vfunc_08() {
    Unk63A8AC::vfunc_08();
}

int Unk63A924::vfunc_18(UiScreenContext* context) {
    return Unk63A8AC::vfunc_18(context);
}

void Unk63A924::vfunc_38(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    if (unk_28 != NULL) {
        UiLayout_Calc(unk_28, 1.0f / 30.0f);
    }
    if (unk_2C != NULL) {
        UiLayout_Calc(unk_2C, 1.0f / 30.0f);
    }
    Play_UiUpdated(play);
}

void Unk63A924::DrawCursor() {
    Unk63A8AC::DrawCursor();
    if (unk_2C != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_2C, LAYOUT_DRAW_QUEUE_TOUCH_BACK, 0);
    }
    if (unk_28 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_28, LAYOUT_DRAW_QUEUE_TOUCH_5, 0);
    }
}

int Unk63A924::vfunc_2C(UiScreenContext* context) {
    vfunc_38(context);
    if (!Unk63A8AC::vfunc_2C(context)) {
        return false;
    }
    return animPlayer == NULL || !animPlayer->playing;
}

void Unk63A924::vfunc_10() {
    Unk63A8AC::vfunc_10();
}

void Unk63A924::vfunc_28(UiScreenContext* context) {
    if (animPlayer != NULL) {
        UiAnimPlayer_Play(animPlayer, anim, 0, 0.0f);
    }
    Audio_PlaySfx(0x100076D);
    Unk63A8AC::vfunc_28(context);
}

#ifdef NON_MATCHING
// The game moves the context before loading its owner, into r2; armcc loads the owner into r0 first.
void Unk63A924::vfunc_30(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D == 4) {
        FUN_00198708(play->unk_11010);
    }
    LayoutManager& layoutMgr = LayoutManager::Get();
    if (unk_28 != NULL) {
        layoutMgr.Destroy(unk_28);
    }
    Unk63A8AC::vfunc_30(context);
}
#endif

bool Unk63A924::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    UiStateLayout* held = GetHeldButton();

    if (held != button) {
        return false;
    }
    if (!arg3) {
        button->SetState(0);
        D_00656010 = NULL;
        if (!arg4) {
            if (unk_34 == button) {
                FUN_00609f28(&D_00729000, 2);
            } else if (unk_38 == button) {
                FUN_00609f28(&D_00729000, 1);
            }
        }
    } else if (arg4) {
        button->SetState(0);
    }
    return true;
}
