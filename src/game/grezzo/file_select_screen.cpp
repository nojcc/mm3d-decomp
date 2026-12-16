/* armcc 5.04 b82 matched TU. */
/* File select's screen (FileSelectScreen, include/z3Dui.h; vtable 0x63A570). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

bool FUN_005ba500(FileSelectScreen* self, UiScreenContext* context) {
    return self->unk_5D0 == 4 || !FUN_005f8934(self->titleBar);
}

bool FUN_005bb548(FileSelectScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

#ifdef NON_MATCHING
// Register swap: the game keeps self in r5 and the manager in r4, armcc the other way round.
void FUN_005bbd38(FileSelectScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.project.FUN_001988e8(self->archiveId)) {
        layoutMgr.project.FUN_001512d4(self->archiveId, 1);
    }
}
#endif

void FUN_005bbdc0(FileSelectScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
}
