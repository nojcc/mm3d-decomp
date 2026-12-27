/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A478 (include/grezzo/class_0063a478.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this file
 * does not emit the vtable. */
#include "grezzo/class_0063a478.h"
#include "grezzo/class_0063c2f0.h"

#ifdef NON_MATCHING
// 3 words off. It matches with the play state's two fields set in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63A478::Init(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    unk_0C = UiCommonLayouts::Get().GetLayout(6);
    FUN_00133acc(unk_0C, 12);
    UiTitleBar_SetDay((UiTitleBarLayout*)unk_0C, Play_ClockStopped(play) ? 0 : gCommonData.save.day);
    UiTitleBar_SetTime(unk_0C, gCommonData.save.time);
    unk_14 = UiCommonLayouts::Get().GetLayout(3);
    unk_10 = LayoutManager::Get().CreateByName("Joker.Main.Play.SubMenu.LapTimeSong");

    u16 time = gCommonData.save.time;

    FUN_005f4c68(unk_10, gCommonData.save.day - 1);
    FUN_005f4b4c(unk_10, time, gCommonData.save.isNight != 0);
    FUN_005f3fb4(unk_10, time, gCommonData.save.isNight != 0);
    ((Unk63C2F0*)unk_10)->vfunc_28(0, 0x1BAF);
    ((Unk63C2F0*)unk_10)->vfunc_28(1, 0x1BB0);
    FUN_005f4b30((UiTimeLayout*)unk_10, this);
    FUN_00133adc(unk_0C);
    FUN_005f4370(unk_10);
    play->unk_0AAC = 0;
    play->unk_CCAC = true;
    unk_18 = 0;
    Audio_PlaySfx(0x100076C);
}
#endif

void Unk63A478::DrawCursor() {
    if (unk_14 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_14, 4, 0);
    }
    if (unk_10 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_10, 5, 0);
    }
    if (unk_0C != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_0C, 2, 0);
    }
}

int Unk63A478::vfunc_2C(UiScreenContext* context) {
    UiLayout_Calc(unk_0C, 1.0f / 30.0f);
    UiLayout_Calc(unk_14, 1.0f / 30.0f);
    UiLayout_Calc(unk_10, 1.0f / 30.0f);
    if (context->owner != NULL && context->owner->gameState != NULL && context->owner->gameState->unk_13D == 4) {
        Play_UiUpdated(context->owner->gameState);
    }
    return !FUN_005f8934(unk_0C) && !FUN_005f445c(unk_10);
}

void Unk63A478::vfunc_30(UiScreenContext* context) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (unk_10 != NULL) {
        layoutMgr.Destroy(unk_10);
    }
}

static inline bool IsInPlay(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    return play != NULL && play->unk_13D == 4;
}

bool Unk63A478::vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context) {
    if (!IsInPlay(context) || button->state == 3) {
        return false;
    }
    if (((UiTimeLayout*)unk_10)->buttons[2] != button) {
        button->SetState(2);
    }
    if (GetHeldButton() != NULL) {
        GetHeldButton()->SetState(0);
    }
    D_00656010 = button;
    return true;
}
