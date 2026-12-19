/* armcc 5.04 b82 matched TU. */
/* The options screen (OptionsScreen, include/z3Dui.h; vtable 0x63A13C). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010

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
