/* armcc 5.04 b82 matched TU. */
/* The main screen (MainScreen_Draw, 0x59B3EC, is its slot 9; its vtable's slots 7 on are at 0x639E80). No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/unk_00729000.h"

void FUN_0059b4f8(void* self, UiScreenContext* context) {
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
