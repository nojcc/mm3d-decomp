/* armcc 5.04 b82 matched TU. */
/* The options screen (OptionsScreen, include/z3Dui.h; vtable 0x63A13C). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010
#include "grezzo/class_0063a708.h"
#include "z3Dmessage.h"

void FUN_005a1ef0(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    self->unk_1AC = 0;
    self->unk_1B0 = 0.0f;
    self->unk_1B8 = NULL;
    self->unk_1AD = 0;
    self->unk_1B4 = -1;
    self->archiveId = layoutMgr.LoadArchive("Joker.Main.Play.Option.gar");
}

void FUN_005a3488(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    D_00656010 = NULL;
    if (self->unk_1B8 != NULL) {
        Unk63C114::Get().Remove(self->unk_1B8);
        self->unk_1B8->vfunc_00();
        FUN_001dace8(D_0072F7F0, self->unk_1B8);
        self->unk_1B8 = NULL;
    }
    ((Unk63CD68*)self->unk_120)->FUN_00602ea8();
    if (self->topBackground != NULL) {
        layoutMgr.Destroy(self->topBackground);
        self->topBackground = NULL;
    }
    if (self->cursor != NULL) {
        layoutMgr.Destroy(self->cursor);
        self->cursor = NULL;
    }
    if (self->list != NULL) {
        layoutMgr.Destroy(self->list);
        self->list = NULL;
    }
    layoutMgr.project.FUN_00161b6c(self->archiveId);
}

s32 FUN_005a3e68(OptionsScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005a4464(OptionsScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
}

void FUN_005a43dc(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.IsLoaded(self->archiveId)) {
        layoutMgr.Load(self->archiveId, 1);
    }
}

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
