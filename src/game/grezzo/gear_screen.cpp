/* armcc 5.04 b82 matched TU. */
/* The gear screen (GearScreen, include/z3Dui.h; vtable 0x63A290). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010

void FUN_005a538c(GearScreen* self) {
    self->titleBar = UiCommonLayouts::Get().GetLayout(6);
    self->picture = UiCommonLayouts::Get().GetLayout(9);
    self->unk_195 = 4;
    self->unk_197 = 0;
    self->unk_1A4 = 0;
}

s32 FUN_005a6c48(GearScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005a6134(GearScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D == 4) {
        FUN_00198708(play->unk_11010);
        play->unk_0100->unk_186 = false;
    }
    LayoutManager& layoutMgr = LayoutManager::Get();
    if (self->page != NULL) {
        layoutMgr.Destroy(self->page);
    }
    if (self->cursor != NULL) {
        layoutMgr.Destroy(self->cursor);
        self->cursor = NULL;
    }
}

void FUN_005a6f04(GearScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
    FUN_005a1c88(context->owner);
    FUN_001d17fc(MessageMgr_Get()->window, 0);
}

static inline void CalcLayout(UiLayout* layout) {
    if (layout != NULL) {
        UiLayout_Calc(layout, 1.0f / 30.0f);
    }
}

// Slot 11: steps the layouts; done once the title bar, the pictograph and the player have stopped.
bool FUN_005a61f4(GearScreen* self, UiScreenContext* context) {
    CalcLayout(self->titleBar);
    CalcLayout(self->picture);
    CalcLayout(self->page);
    CalcLayout(self->touchBackground);
    CalcLayout(self->cursor);

    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    Play_UiUpdated(play);
    if (FUN_005f8934(self->titleBar)) {
        return false;
    }
    if (!FUN_001bd8d8(self->picture)) {
        return false;
    }
    return !(self->player != NULL && self->player->playing);
}
