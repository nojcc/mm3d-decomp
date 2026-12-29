/* armcc 5.04 b82 matched TU. */
/* FUN_002ea084 (0x2EA084): as mm's EnFsn_EndInteraction: stops the cutscene, closes the message and goes back to
 * idle. FUN_00266210 (0x266210): as mm's EnFsn_BeginInteraction: once its cutscene starts, goes on by the player's
 * mask and what there is to sell. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void FUN_002ea084(EnFsn* self, PlayState* play) {
    if (self->cutsceneState == ENFSN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENFSN_CUTSCENESTATE_STOPPED;
    }
    Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play);
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    Interface_SetHudVisibility(50);
    self->drawCursor = 0;
    self->stickLeftPrompt.isEnabled = false;
    self->stickRightPrompt.isEnabled = false;
    play->interfaceCtx.bButtonInterfaceDoActionActive = 0;
    play->interfaceCtx.bButtonInterfaceDoAction = 0;
    self->actor.textId = 0;
    self->actionFunc = FUN_00425a58;
}

#define STOLEN_ITEMS (*(u32*)gCommonData.save.unk_121C)
#define STOLEN_ITEM_1 ((STOLEN_ITEMS & 0xFF000000) >> 24)
#define STOLEN_ITEM_2 ((STOLEN_ITEMS & 0x00FF0000) >> 16)

static inline s32 EnFsn_HasItemsToSell(void) {
    if (CURRENT_DAY != 3) {
        if (STOLEN_ITEM_1 != 0) {
            return true;
        }
        if (STOLEN_ITEM_2 != 0) {
            return true;
        }
        return false;
    } else {
        if (STOLEN_ITEM_1 != 0) {
            return true;
        }
        if (STOLEN_ITEM_2 != 0) {
            return true;
        }
        if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(33, 0x04))) {
            return true;
        }
        return false;
    }
}

void FUN_00266210(EnFsn* self, PlayState* play) {
    if (self->cutsceneState == ENFSN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENFSN_CUTSCENESTATE_PLAYING;
            if (Player_GetMask(play) == 0) {
                if (EnFsn_HasItemsToSell()) {
                    self->actionFunc = FUN_003200fc;
                } else {
                    self->isSelling = false;
                    self->actionFunc = EnFsn_StartBuying;
                }
            } else {
                self->actionFunc = FUN_002661cc;
            }
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}
}
