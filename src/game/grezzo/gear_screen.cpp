/* armcc 5.04 b82 matched TU. */
/* The gear screen (GearScreen, include/z3Dui.h; vtable 0x63A290). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010
#include "grezzo/ui_layouts.h"

void FUN_005a538c(GearScreen* self) {
    self->titleBar = UiCommonLayouts::Get().GetLayout(6);
    self->picture = UiCommonLayouts::Get().GetLayout(9);
    self->unk_195 = 4;
    self->unk_197 = 0;
    self->unk_1A4 = 0;
}

// Asks for a change of screen while Game_Loop would make one.
static inline void ChangeScreen(UiScreenContext* context, void* screen) {
    if (context->unk_10 && context->unk_11) {
        context->nextScreen = screen;
    }
}

static inline void PauseWindow(s32 arg) {
    FUN_00606b1c(MessageMgr_Get()->window, arg);
}

void FUN_005a58e8(GearScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play == NULL) {
        return;
    }
    self->pressed = self->held & ~self->heldPrev;
    self->heldPrev = self->held;
    self->held = 0;
    if (CHECK_BTN_ANY(CONTROLLER1(&play->state)->buttonsPressed, PAD_B) || self->pressed != 0) {
        FUN_001b6be4((struct Unk1B6BA0*)self->picture, 0);
        FUN_001d17fc(MessageMgr_Get()->window, 0);

        bool silent = self->pressed != 0;

        self->cursorShown = 0;
        if (self->titleBar != NULL) {
            FUN_00133b0c(self->titleBar);
        }
        if (self->player != NULL) {
            UiAnimPlayer_Play(self->player, self->outAnim, 0, 0.0f);
        }
        if (!silent) {
            Audio_PlaySfx(0x100076D);
        }
        if (self->pressed != 0) {
            self->unk_1A4 = 1;
            ChangeScreen(context, UiScreenMgr::Get().GetScreen(UI_SCREEN_OPTIONS));
        } else {
            ChangeScreen(context, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
        }
    } else if (CHECK_BTN_ANY(CONTROLLER1(&play->state)->buttonsPressed, PAD_A)) {
        if (self->unk_195 == 4) {
            if (CHECK_QUEST_ITEM(QUEST_PICTOGRAPH)) {
                if (FUN_00611208((struct Unk610CC8*)self->picture)) {
                    if (context->owner != NULL) {
                        FUN_005a1c1c((struct Unk5A1C1C*)context->owner, 0x76);
                        PauseWindow(0);
                    }
                    FUN_001b6ba0((struct Unk1B6BA0*)self->picture, 0);
                    Audio_PlaySfx(0x1000774);
                } else {
                    FUN_005a5448(self, context);
                    Audio_PlaySfx(0x1000776);
                }
            } else {
                Audio_PlaySfx(0x1000772);
            }
        }
    } else {
        FUN_005a580c(self, context);
    }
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
