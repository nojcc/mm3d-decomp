/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A0DC (include/grezzo/class_0063a0dc.h), the screens' base. No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a0dc.h"
#include "z3Dlayout.h"
#include "z3Dmessage.h"

void Unk63A0DC::vfunc_10() {
}

int Unk63A0DC::vfunc_18(UiScreenContext* context) {
    return true;
}

void Unk63A0DC::Init(UiScreenContext* context) {
    cursorsShown = 0;
}

void Unk63A0DC::Update(UiScreenContext* context) {
}

void Unk63A0DC::DrawCursor() {
    LayoutDrawManager* mgr = LayoutDrawManager_Get();
    u32 i;

    LayoutDrawManager_Draw(mgr, touchBackground, LAYOUT_DRAW_QUEUE_TOUCH_BACK, 0);
    for (i = 0; i < 2; i++) {
        if (cursorsShown & (1 << i)) {
            LayoutDrawManager_Draw(mgr, cursors[i], LAYOUT_DRAW_QUEUE_TOUCH_5, 6 - i);
        }
    }
}

void Unk63A0DC::vfunc_28(UiScreenContext* context) {
    D_00656010 = 0;
    FUN_001d17fc(MessageMgr_Get()->window, 0);
}

void Unk63A0DC::vfunc_30(UiScreenContext* context) {
}

void Unk63A0DC::vfunc_38(UiScreenContext* context) {
    UiOwner* owner = context->owner;
    f32 step = owner->step;
    PlayState* play;
    u32 i;

    UiLayout_Calc(touchBackground, step);
    for (i = 0; i < 2; i++) {
        UiLayout_Calc(cursors[i], step);
    }
    play = owner->gameState;
    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    Play_UiUpdated(play);
}
