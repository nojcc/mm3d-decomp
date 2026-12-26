/* armcc 5.04 b82 matched TU. */
/* The Ocarina screen (OcarinaScreen, include/z3Dui.h; vtable 0x63A2F0). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c470.h"
#include "grezzo/class_0063cd18.h"

void FUN_005a6f38(OcarinaScreen* self) {
    self->archiveId = LayoutManager::Get().project.FUN_0015a724("Joker.Main.Play.Ocarina.gar");
}

s32 FUN_005a7c98(OcarinaScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

#ifdef NON_MATCHING
// 5 words off: the game loads gCommonData's address before the player's form, armcc after it.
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
    layoutMgr.Free(self->archiveId);
}
#endif

static inline UiWidget* GetRoot(UiLayout* layout) {
    return &layout->root;
}

static inline void ShowNote(OcarinaScreen* self, s32 i, u8 note) {
    FUN_0060276c(self->notes[i], note);
}

// Moves the song list's cursor to a song, and shows its message and its notes.
void FUN_005a80a0(OcarinaScreen* self, UiScreenContext* context, s32 song) {
    s32 i;

    if (self->songCursor == song) {
        return;
    }
    UiWidgetPlace_SetTranslate(&GetRoot(self->cursor)->place, FUN_005f7dc8((Unk63C470*)self->listLayout, song));
    if (FUN_005f7e84((Unk63C470*)self->listLayout, song)) {
        ((Unk63C470*)self->listLayout)->vfunc_28(D_00620D48[song]);

        u8 item = gOcarinaListSongs[song];
        s32 index = item - OCARINA_LIST_SONG_BASE;

        if (item == 33) {
            index = 22;
        }
        for (i = 0; i < 8; i++) {
            if (i < gOcarinaSongButtons[index][0] && !(index == 22 && gCommonData.save.unk_12F1 == 0)) {
                ShowNote(self, i, gOcarinaSongButtons[index][i + 1]);
            } else {
                FUN_001d74f4(self->notes[i]);
            }
        }
    } else {
        ((Unk63C470*)self->listLayout)->vfunc_28(0);
        for (i = 0; i < 8; i++) {
            FUN_001d74f4(self->notes[i]);
        }
    }
    if (self->songCursor >= 0) {
        Audio_PlaySfx(0x1000775);
    }
    self->songCursor = song;
}
