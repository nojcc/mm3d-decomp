/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_MonkeyTiedUp_ReactToWrongInstrument. `this` is `self`. MM3D's: FUN_001d8a2c is called when the ocarina ends
 * (0x447400), CutsceneManager_IsNext takes 0 (0x447494) and CutsceneManager_Queue takes 1 (0x4474D8). */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// 46 words off: the game stores the next cutscene id once for each value (0x4474C0, 0x4474C8). It matches with if and
// else in place of mm's ?:, whose only reason is the generated code, so it is ruled out.
static void EnMnk_MonkeyTiedUp_SetAnim(EnMnk* self, s32 animIndex) {
    FUN_004b103c(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

void EnMnk_MonkeyTiedUp_ReactToWrongInstrument(EnMnk* self, PlayState* play) {
    Actor* actor = &self->actor;

    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x8D4:
            case 0x8DA:
            case 0x8DB:
                Message_CloseTextbox(play);
                self->actionFunc = FUN_00447108;
                play->msgCtx.ocarinaMode = OCARINA_MODE_END;
                FUN_001d8a2c(0);
                EnMnk_MonkeyTiedUp_SetAnim(self, MONKEY_TIEDUP_ANIM_WAIT);
                if (self->csId != CS_ID_NONE) {
                    CutsceneManager_Stop(self->csId);
                    self->actor.csId = self->csIdList[0];
                    self->csId = CS_ID_NONE;
                    return;
                }
                break;

            case 0x8D5:
                Message_ContinueTextbox(play, 0x8DA);
                EnMnk_MonkeyTiedUp_SetAnim(self, MONKEY_TIEDUP_ANIM_CONFUSED);
                break;

            case 0x8D6:
                Message_ContinueTextbox(play, 0x8DB);
                EnMnk_MonkeyTiedUp_SetAnim(self, MONKEY_TIEDUP_ANIM_CONFUSED);
                break;

            default:
                break;
        }
    }

    if (actor->csId != CS_ID_NONE) {
        if (CutsceneManager_IsNext(actor->csId, 0)) {
            CutsceneManager_Start(actor->csId, actor);

            self->csId = actor->csId;
            actor->csId = (actor->csId == self->csIdList[0]) ? self->csIdList[1] : CS_ID_NONE;
        } else {
            CutsceneManager_Queue(actor->csId, 1);
        }
    }
}
#endif
}
