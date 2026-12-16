/* armcc 5.04 b82 matched TU. */
/* The title's screen (TitleScreen, include/z3Dui.h; vtable 0x63A350). No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"

void FUN_005a8278(TitleScreen* self) {
    self->archiveId = LayoutManager::Get().project.FUN_0015a724("Joker.Main.Startup.gar");
}

void FUN_005a8390(TitleScreen* self, UiScreenContext* context) {
    LayoutManager::Get().project.FUN_00161b6c(self->archiveId);
}

s32 FUN_005a8540(TitleScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

#ifdef NON_MATCHING
// Register swap: the game keeps self in r5 and the manager in r4, armcc the other way round.
void FUN_005a8610(TitleScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.project.FUN_001988e8(self->archiveId)) {
        layoutMgr.project.FUN_001512d4(self->archiveId, 0);
    }
}
#endif
