/* armcc 5.04 b82 matched TU. */
/* File select's screen (FileSelectScreen, include/z3Dui.h; vtable 0x63A570). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063a708.h"
#include "grezzo/class_0063c814.h"

bool FUN_005ba500(FileSelectScreen* self, UiScreenContext* context) {
    return self->unk_5D0 == 4 || !FUN_005f8934(self->titleBar);
}

bool FUN_005bb548(FileSelectScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005b6590(FileSelectScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    self->archiveId = layoutMgr.LoadArchive("Joker.Main.FileSelect.gar");
    self->filesId = layoutMgr.FindId("Joker.Main.FileSelect.FileSelect");
    self->plateId = layoutMgr.FindId("Joker.Main.FileSelect.FilePlate");
    self->detailsId = layoutMgr.FindId("Joker.Main.FileSelect.UpPlateDetail");
    self->topBackgroundId = layoutMgr.FindId("Joker.Main.FileSelect.UpFileSelectBg");
    self->dialogsId = layoutMgr.FindId("Joker.Main.PopupWindow");
    self->unk_5D1 = 0;
    self->unk_5DC = NULL;
}

// The archive stays loaded when the next screen is the options'.
void FUN_005ba370(FileSelectScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();
    s32 i;

    D_00656010 = NULL;
    ((Unk63CD68*)self->unk_064)->FUN_00602ea8();
    if (self->details != NULL) {
        layoutMgr.Destroy(self->details);
        self->details = NULL;
    }
    for (i = 0; i < 3; i++) {
        if (self->plates[i] != NULL) {
            UiWidget_SetLayout(self->spots[i], self->spotLayouts[i]);
            layoutMgr.Destroy(self->plates[i]);
            self->plates[i] = NULL;
        }
    }
    if (self->dialogs != NULL) {
        layoutMgr.Destroy((UiLayout*)self->dialogs);
        self->dialogs = NULL;
    }
    if (self->files != NULL) {
        layoutMgr.Destroy((UiLayout*)self->files);
        self->files = NULL;
    }
    if (self->topBackground != NULL) {
        layoutMgr.Destroy(self->topBackground);
        self->topBackground = NULL;
    }

    UiScreenContext* context = UiScreenContext_Get();
    void* options = UiScreenMgr::Get().GetScreen(UI_SCREEN_OPTIONS);

    if (context->nextScreen != options) {
        layoutMgr.project.FUN_00161b6c(self->archiveId);
    }
    self->unk_5D1 = 0;
}

void FUN_005bbd38(FileSelectScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.IsLoaded(self->archiveId)) {
        layoutMgr.Load(self->archiveId, 1);
    }
}

void FUN_005bbdc0(FileSelectScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
}
