/* armcc 5.04 b82 matched TU. */
/* The title's screen (TitleScreen, include/z3Dui.h; vtable 0x63A350). No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart.
 * FUN_005a82fc (0x5A82FC) and FUN_005a8314 (0x5A8314), which En_Mag's update calls (0x39F634, 0x39F3B8), play the
 * select and the in animation once. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

void FUN_005a8278(TitleScreen* self) {
    self->archiveId = LayoutManager::Get().project.FUN_0015a724("Joker.Main.Startup.gar");
}

void FUN_005a8390(TitleScreen* self, UiScreenContext* context) {
    LayoutManager::Get().project.FUN_00161b6c(self->archiveId);
}

s32 FUN_005a8540(TitleScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005a85a8(TitleScreen* self) {
    if (!self->animPlayer->playing && self->animPlayer->anim == self->anims[TITLE_ANIM_IN]) {
        UiAnimPlayer_Play(self->animPlayer, self->anims[TITLE_ANIM_IDLE], 1, 0.0f);
    }
    UiLayout_Calc(self->touchBackground, 1.0f / 30);
    UiLayout_Calc(self->pressStart, 1.0f / 30);
}

void FUN_005a835c(TitleScreen* self) {
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, LAYOUT_DRAW_QUEUE_TOUCH_BACK, 0);
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->pressStart, LAYOUT_DRAW_QUEUE_TOUCH_5, 0);
}

void FUN_005a8610(TitleScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.IsLoaded(self->archiveId)) {
        layoutMgr.Load(self->archiveId, 0);
    }
}

// Slot 7: makes the layout, finds its three animations by name and starts its player.
void FUN_005a8400(TitleScreen* self) {
    LayoutManager& manager = LayoutManager::Get();

    self->touchBackground = UiCommonLayouts::Get().GetLayout(3);
    self->pressStart = manager.Create(manager.project.FindId("Joker.Main.Startup.MenuStartup"), LAYOUT_CREATE_FLAGS);
    for (u32 i = 0; i < 3; i++) {
        self->anims[i] = UiLayout_FindAnim(self->pressStart, D_00656AF0[i]);
    }
    self->animPlayer = (UiAnimPlayer*)UiLayout_FindPlayer(self->pressStart, "main");
    FUN_00179e40(self->animPlayer);
}

void FUN_005a82fc(TitleScreen* self) {
    UiAnimPlayer_Play(self->animPlayer, self->anims[TITLE_ANIM_SELECT], 0, 0.0f);
}

void FUN_005a8314(TitleScreen* self) {
    UiAnimPlayer_Play(self->animPlayer, self->anims[TITLE_ANIM_IN], 0, 0.0f);
}

extern "C" {
void FUN_00179e38(TitleScreen* self) {
    FUN_00179e40(self->animPlayer);
}
}
