/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A708 (include/grezzo/class_0063a708.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this file
 * does not emit the vtable. */
#include "grezzo/class_0063a708.h"

void Unk63A708::Init(UiScreenContext* context) {
    PlayState* play;

    LayoutManager::Get();
    play = context->owner->gameState;
    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    unk_20 = UiCommonLayouts::Get().GetLayout(3);
    unk_04.FUN_00602890(context->owner->gameState);
    unk_04.FUN_00602800();
    play->unk_0AAC = 1;
    play->unk_CCAC = false;
}

// Asks for screen at the next screen step, as UiScreenMgr::ChangeScreen does, but of the context at hand.
static inline void ChangeScreen(UiScreenContext* context, void* screen) {
    if (context->unk_10 && context->unk_11) {
        context->nextScreen = screen;
    }
}

void Unk63A708::Update(UiScreenContext* context) {
    if (unk_04.unk_0C) {
        unk_04.FUN_00602ac0(1.0f / 30.0f);
        UiLayout_Calc(unk_20, 1.0f / 30.0f);
        if (!unk_04.unk_0C) {
            if (FUN_001ee25c() != 1) {
                gCommonData.circlePadPro = false;
            }
            ChangeScreen(context, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
        }
    }
}

void Unk63A708::DrawCursor() {
    Color_RGBAf color;

    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 0.5f;

    func_00179AE8(FUN_00175a88(), 2, &color, 0);
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_20, 4, 0);
    unk_04.FUN_00602a80();
}

void Unk63A708::vfunc_30(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    unk_04.FUN_00602ea8();
    unk_20 = NULL;
    play->unk_0AAC = 0;
    play->unk_CCAC = true;
    play->unk_CCC1 = false;
}
