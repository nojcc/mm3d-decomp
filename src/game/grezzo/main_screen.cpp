/* armcc 5.04 b82 matched TU. */
/* The main screen (MainScreen_Draw, 0x59B3EC, is its slot 9; its vtable's slots 7 on are at 0x639E80). No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/unk_00729000.h"

void FUN_0059b4f8(MainScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D == 4) {
        play->unk_0AAC = 3;
        play->unk_CCAC = false;
    }
    FUN_0010845c(&D_00729000, 0);
}

// The context's owner. A function, because the game reads it before the first layout is tested and drawn.
static inline UiOwner* GetOwner(UiScreenContext* context) {
    return context->owner;
}

extern "C" void MainScreen_Draw(MainScreen* self, UiScreenContext* context) {
    UiOwner* owner = GetOwner(context);

    if (self->unk_3C != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_3C, 4, 0);
    }
    if (!FUN_00610cc8((Unk610CC8*)self->unk_40) ||
        UiScreenMgr::IsSame(context->nextScreen, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAP))) {
        PlayState* play = owner->gameState;

        if (play != NULL && play->unk_13D == 4) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_40, 4, 0);
            MainScreen_DrawMinimap(play);
        }
    }
    if (self->unk_38 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_38, 5, 3);
    }
}

// The running game state if it is the play state.
static inline PlayState* PlayOf(UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    return play;
}

static inline void Step(MainScreen* self, UiScreenContext* context, f32 step) {
    UiOwner* owner = context->owner;
    PlayState* play = PlayOf(context);

    MainScreen_UpdateButtons(self, context);
    FUN_0059aca8(self);
    FUN_0059b1b0(self, owner);
    FUN_0059b040(self);
    if (play == NULL || play->gameOverState == 0 || play->gameOverState >= 20) {
        FUN_0059ae2c(self);
    }
    UiLayout_Calc(self->unk_38, step);
    UiLayout_Calc(self->unk_40, step);
    UiLayout_Calc(self->unk_3C, step);
}

void FUN_0059b644(MainScreen* self, UiScreenContext* context) {
    PlayState* play;

    FUN_0010845c(&D_00729000, true);
    FUN_00601bf0(self->unk_7C, false);
    UiAnimPlayer_SetFrame(self->unk_B8, 0.0f);
    UiAnimPlayer_Play(self->unk_94, UiLayout_FindAnim(self->unk_38, "in_menu_top_anim"), 0, 0.0f);
    FUN_001e4388(1, 0.0f);
    FUN_001e4388(0, 1.0f);
    FUN_001e4518(1, 0.0f);
    FUN_001e4518(0, 1.0f);
    self->unk_1E6 = -1;
    self->unk_1E4 = -1;
    self->unk_1E2 = -1;
    self->unk_1E0 = -1;
    play = context->owner->gameState;
    if (play != NULL && play->unk_13D == 4) {
        FUN_00188354(play);
    }
    MainScreen_UpdateButtons(self, context);
    FUN_004cde68(0xC0, 0xA0);
    FUN_004dba48(0);
    if (self->unk_1EF) {
        FUN_001d8a2c(0);
    }
    self->unk_1EE = 0;
    Step(self, context, 0.0f);
}
