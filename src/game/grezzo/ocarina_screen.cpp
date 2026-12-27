/* armcc 5.04 b82 matched TU. */
/* The Ocarina screen (OcarinaScreen, include/z3Dui.h; vtable 0x63A2F0). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c328.h"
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

// Asks for a change of screen while Game_Loop would make one.
static inline void ChangeScreen(UiScreenContext* context, void* screen) {
    if (context->unk_10 && context->unk_11) {
        context->nextScreen = screen;
    }
}

void OcarinaScreen_Update(OcarinaScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }
    if (self->touchBackground != NULL) {
        UiLayout_Calc(self->touchBackground, 1.0f / 30.0f);
    }

    MessageWindow* window = MessageMgr_Get()->window;

    FUN_005f55dc((Unk63C328*)self->playLayout, FUN_00606a7c(window));
    FUN_005f532c((Unk63C328*)self->playLayout, FUN_00606a58(window));
    if (self->changingPage) {
        if (self->playPage) {
            if (FUN_005f5370((struct Unk5F5370*)self->playLayout)) {
                UiLayout_Calc(self->playLayout, 1.0f / 30.0f);
                if (!FUN_005f5370((struct Unk5F5370*)self->playLayout)) {
                    self->playPage = !self->playPage;
                    FUN_005f7eac((struct Unk5F7EAC*)self->listLayout);
                    UiLayout_Calc(self->listLayout, 1.0f / 30.0f);
                }
            } else {
                UiLayout_Calc(self->playLayout, 1.0f / 30.0f);
                if (!FUN_005f52bc((Unk63C328*)self->playLayout)) {
                    self->changingPage = false;
                }
            }
        } else {
            if (FUN_005f8074((struct Unk5F8074*)self->listLayout)) {
                UiLayout_Calc(self->listLayout, 1.0f / 30.0f);
                if (!FUN_005f8074((struct Unk5F8074*)self->listLayout)) {
                    self->playPage = !self->playPage;
                    FUN_005f5620((struct Unk5F5204*)self->playLayout);
                    UiLayout_Calc(self->playLayout, 1.0f / 30.0f);
                }
            } else {
                UiLayout_Calc(self->listLayout, 1.0f / 30.0f);
                if (!FUN_005f7ff8((struct Unk5F7FF8*)self->listLayout)) {
                    self->changingPage = false;

                    void* anim = UiLayout_FindAnim(self->cursor, "blink_frame_anim");

                    UiAnimPlayer_Play(UiLayout_FindPlayer(self->cursor, "main"), anim, 1, 0.0f);
                }
            }
        }
        return;
    }
    if (!(play->msgCtx.ocarinaMode != OCARINA_MODE_END && play->msgCtx.ocarinaMode != OCARINA_MODE_NONE &&
          FUN_006065d8(window))) {
        if (self->playPage) {
            FUN_005f5290((struct Unk5F5204*)self->playLayout);
        } else {
            FUN_005f7f38((struct Unk5F7EAC*)self->listLayout);
        }

        MainScreen* mainScreen = (MainScreen*)UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN);

        if (play->msgCtx.unk_402 == 0) {
            mainScreen->unk_1EF = 0;
        } else {
            Audio_PlaySfx(0x100076D);
        }
        ChangeScreen(context, self->unk_3C);
    } else if (self->playPage) {
        FUN_005a6fc0(self, context);
    } else {
        FUN_005a7258(self, context);
    }
}

// Moves the song list's cursor to a song, and shows its message and its notes.
#ifdef NON_MATCHING
// 7 words off. It matches with the root taken through a getter and the notes shown through a helper that
// nothing shows the game has, which is steering (CONTRIBUTING section 6).
void FUN_005a80a0(OcarinaScreen* self, UiScreenContext* context, s32 song) {
    s32 i;

    if (self->songCursor == song) {
        return;
    }
    UiWidgetPlace_SetTranslate(&self->cursor->root.place, FUN_005f7dc8((Unk63C470*)self->listLayout, song));
    if (FUN_005f7e84((Unk63C470*)self->listLayout, song)) {
        ((Unk63C470*)self->listLayout)->vfunc_28(D_00620D48[song]);

        u8 item = gOcarinaListSongs[song];
        s32 index = item - OCARINA_LIST_SONG_BASE;

        if (item == 33) {
            index = 22;
        }
        for (i = 0; i < 8; i++) {
            if (i < gOcarinaSongButtons[index][0] && !(index == 22 && gCommonData.save.unk_12F1 == 0)) {
                FUN_0060276c(self->notes[i], gOcarinaSongButtons[index][i + 1]);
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
#endif
