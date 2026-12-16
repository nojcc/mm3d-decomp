/* armcc 5.04 b82 matched TU. */
/* The Ocarina screen (OcarinaScreen, include/z3Dui.h; vtable 0x63A2F0). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

void FUN_005a6f38(OcarinaScreen* self) {
    self->archiveId = LayoutManager::Get().project.FUN_0015a724("Joker.Main.Play.Ocarina.gar");
}

s32 FUN_005a7c98(OcarinaScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

#ifdef NON_MATCHING
// The game loads gCommonData's address before the player's form, and keeps the manager in r5 and 0 in r6; armcc the
// other way round in both.
void FUN_005a7704(OcarinaScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D == 4) {
        Player* player = GET_PLAYER(play);

        if (player != NULL) {
            gCommonData.save.unk_14E3 |= 1 << player->transformation;
        }
    }
    D_00656010 = 0;
    LayoutManager& layoutMgr = LayoutManager::Get();
    if (self->listLayout != NULL) {
        layoutMgr.Destroy(self->listLayout);
        self->listLayout = NULL;
    }
    if (self->playLayout != NULL) {
        layoutMgr.Destroy(self->playLayout);
        self->playLayout = NULL;
    }
    if (self->cursor != NULL) {
        layoutMgr.Destroy(self->cursor);
        self->cursor = NULL;
    }
    layoutMgr.project.FUN_00161b6c(self->archiveId);
}
#endif
