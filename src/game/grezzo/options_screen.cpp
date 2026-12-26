/* armcc 5.04 b82 matched TU. */
/* The options screen (OptionsScreen, include/z3Dui.h; vtable 0x63A13C). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010
#include "grezzo/class_0063a708.h"
#include "z3Dmessage.h"

#ifdef NON_MATCHING
// The game zeroes the fields through r1 and loads the project's address before the store of -1; armcc uses r0.
void FUN_005a1ef0(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    self->unk_1AC = 0;
    self->unk_1B0 = 0.0f;
    self->unk_1B8 = 0;
    self->unk_1AD = 0;
    self->unk_1B4 = -1;
    self->archiveId = layoutMgr.project.FUN_0015a724("Joker.Main.Play.Option.gar");
}
#endif

s32 FUN_005a3e68(OptionsScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005a4464(OptionsScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
}

#ifdef NON_MATCHING
// Register swap: the game keeps self in r5 and the manager in r4, armcc the other way round.
void FUN_005a43dc(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.project.FUN_001988e8(self->archiveId)) {
        layoutMgr.project.FUN_001512d4(self->archiveId, 1);
    }
}
#endif

// Slot 9: dims the top screen in play, or shows the message window there while it is up.
void OptionsScreen_Draw(OptionsScreen* self, UiScreenContext* context) {
    if (context->owner->gameState->unk_13D == 4) {
        Color_RGBAf color;

        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 0.5f;
        func_00179AE8(FUN_00175a88(), 2, &color, 0);
    } else {
        MessageWindow* window = MessageMgr_Get()->window;

        if (!FUN_001df924(window)) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), (UiLayout*)window, 3, 0);
        }
    }
    if (self->list != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->list, 5, 3);
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, 4, 0);
    }
    if (self->cursor != NULL && !self->unk_09 && (self->unk_08 == 2 || self->unk_08 == 4)) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->cursor, 5, 4);
    }
    if (self->topBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topBackground, 0, 1);
    }
    if (self->titleBar != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->titleBar, 2, 0);
    }
    ((Unk63CD68*)self->unk_120)->FUN_00602a80();
}
