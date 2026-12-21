/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A0DC (include/grezzo/class_0063a0dc.h), the screens' base. No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor, its key
 * function, is not defined here, so this file does not emit the vtable. FUN_005a15b4 swaps the byte pairs at +0x18
 * and +0x1A (the +0x1A pair into temporaries: that direction gives the game's order), and FUN_005a1b00 shows or hides
 * cursor 1. vfunc_08 makes the two cursors from Joker.Main.Play.SubMenu.CursorItemCollect and starts their
 * animations, and takes the touch background from UiCommonLayouts. */
#include "grezzo/class_0063a0dc.h"
#include "z3Dlayout.h"
#include "z3Dmessage.h"

Unk63A0DC::Unk63A0DC() {
    cursorsShown = 0;
    unk_1D = 0;
}

void Unk63A0DC::vfunc_08() {
    LayoutManager& mgr = LayoutManager::Get();
    u16 id;
    u32 i;

    touchBackground = UiCommonLayouts::Get().GetLayout(3);
    id = mgr.project.FindId("Joker.Main.Play.SubMenu.CursorItemCollect");
    for (i = 0; i < 2; i++) {
        cursors[i] = mgr.Create(id, 0x30000);
    }
    for (i = 0; i < 2; i++) {
        cursorPlayers[i] = UiLayout_FindPlayer(cursors[i], "main");
    }
    if (cursorPlayers[0] != NULL) {
        UiAnimPlayer_Play(cursorPlayers[0], UiLayout_FindAnim(cursors[0], "blink_frame_anim"), 1, 0.0f);
    }
    if (cursorPlayers[1] != NULL) {
        UiAnimPlayer_Play(cursorPlayers[1], UiLayout_FindAnim(cursors[1], "replace_frame_anim"), 0, 0.0f);
    }
    unk_18[0] = unk_18[1] = unk_1A[0] = unk_1A[1] = 0;
}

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

void FUN_005a15b4(Unk63A0DC* self) {
    u8 x = self->unk_1A[0];
    u8 y = self->unk_1A[1];

    self->unk_1A[0] = self->unk_18[0];
    self->unk_1A[1] = self->unk_18[1];
    self->unk_18[0] = x;
    self->unk_18[1] = y;
}

void FUN_005a1b00(Unk63A0DC* self, bool shown) {
    if (shown) {
        self->cursorsShown |= 2;
    } else {
        self->cursorsShown &= ~2;
    }
}
