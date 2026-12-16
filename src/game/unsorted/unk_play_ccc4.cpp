/* armcc 5.04 b82 matched TU. */
/* Functions of the object PlayState.unk_CCC4 points to (include/unk_play_ccc4.h). No assert string names the
 * file, so the name is a placeholder. No zeldaret counterpart. */
#include "global.h"
#include "unk_play_ccc4.h"

extern "C" {

#ifdef NON_MATCHING
// Both: the game keeps the guard's address in r6 and 0xFFFF in r5, armcc the other way round.
void FUN_001687b4(UnkPlayCCC4* self) {
    if (self->perfectLayout != NULL) {
        LayoutManager::Get().Destroy(self->perfectLayout);
        self->perfectLayout = NULL;
    }
    if (self->perfectArchiveId != 0xFFFF) {
        LayoutManager::Get().project.FUN_00161b6c(self->perfectArchiveId);
        self->perfectArchiveId = 0xFFFF;
    }
}

void FUN_00168898(UnkPlayCCC4* self) {
    if (self->countdownLayout != NULL) {
        LayoutManager::Get().Destroy(self->countdownLayout);
        self->countdownLayout = NULL;
    }
    if (self->countdownArchiveId != 0xFFFF) {
        LayoutManager::Get().project.FUN_00161b6c(self->countdownArchiveId);
        self->countdownArchiveId = 0xFFFF;
    }
}
#endif

void FUN_005f2988(UnkPlayCCC4* self) {
    if (self->perfectLayout == NULL && self->perfectArchiveId == 0xFFFF) {
        LayoutManager& layoutMgr = LayoutManager::Get();

        self->perfectArchiveId = layoutMgr.project.FUN_0015a724(D_00656628.perfectArchive);
        if (layoutMgr.project.FUN_001988e8(self->perfectArchiveId)) {
            self->perfectLayout =
                layoutMgr.Create(layoutMgr.project.FindId(D_00656628.perfectLayout), LAYOUT_CREATE_FLAGS);
        } else {
            layoutMgr.project.FUN_001512d4(self->perfectArchiveId, 0);
        }
    }
}

void FUN_005f2a68(UnkPlayCCC4* self) {
    if (self->countdownLayout == NULL && self->countdownArchiveId == 0xFFFF) {
        LayoutManager& layoutMgr = LayoutManager::Get();

        self->countdownArchiveId = layoutMgr.project.FUN_0015a724(D_00656628.countdownArchive);
        if (layoutMgr.project.FUN_001988e8(self->countdownArchiveId)) {
            self->countdownLayout =
                layoutMgr.Create(layoutMgr.project.FindId(D_00656628.countdownLayout), LAYOUT_CREATE_FLAGS);
        } else {
            layoutMgr.project.FUN_001512d4(self->countdownArchiveId, 0);
        }
    }
}
}
