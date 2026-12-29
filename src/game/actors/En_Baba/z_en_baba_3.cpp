/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baba/z_en_baba.c.
 * EnBaba_Talk. `this` is `self`. MM3D's: the message is closed by FUN_001d17fc, the last state is TEXT_STATE_NONE,
 * tested without Message_ShouldAdvance (0x2B4A00), the transition clears unk_C535 (0x2B4A30, 0x2B4ACC), and there is
 * one transition after the notebook's two tests (0x2B4AAC), where mm has two. */
#include "game/actors/En_Baba/z_en_baba.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: registers.
static void EnBaba_TriggerTransition(PlayState* play, u16 nextEntrance) {
    play->nextEntrance = nextEntrance;
    play->transitionType = TRANS_TYPE_64;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = TRANS_TYPE_64;
    play->transitionTrigger = TRANS_TRIGGER_START;
}

void EnBaba_Talk(EnBaba* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            if (self->stateFlags & BOMB_SHOP_LADY_STATE_END_CONVERSATION) {
                self->stateFlags &= ~BOMB_SHOP_LADY_STATE_END_CONVERSATION;
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                if (self->stateFlags & BOMB_SHOP_LADY_STATE_AUTOTALK) {
                    if (!CHECK_QUEST_ITEM(QUEST_BOMBERS_NOTEBOOK) ||
                        (play->msgCtx.bombersNotebookEventQueueCount == 0)) {
                        SET_WEEKEVENTREG(WEEKEVENTREG_81_02);
                        EnBaba_TriggerTransition(play, ENTRANCE(NORTH_CLOCK_TOWN, 7));
                    }
                } else {
                    self->textId = 0;
                    self->actionFunc = EnBaba_Idle;
                }
            } else if (self->stateFlags & BOMB_SHOP_LADY_STATE_GIVE_BLAST_MASK) {
                self->stateFlags &= ~BOMB_SHOP_LADY_STATE_GIVE_BLAST_MASK;
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->actionFunc = EnBaba_GiveBlastMask;
            } else {
                EnBaba_HandleConversation(self, play);
            }
        }
    } else if ((talkState == TEXT_STATE_NONE) && (play->msgCtx.bombersNotebookEventQueueCount == 0)) {
        SET_WEEKEVENTREG(WEEKEVENTREG_81_02);
        EnBaba_TriggerTransition(play, ENTRANCE(NORTH_CLOCK_TOWN, 7));
    }
}
#endif
}
