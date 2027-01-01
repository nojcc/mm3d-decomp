/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * FUN_003bba58 (0x3BBA58) is not in mm: a talk in its own cutscene (unk_BC2), which ends as mm's func_80C0C0F4 does,
 * with func_80C0C238 as the next action. Written from the game's code. */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

void FUN_003bba58(EnBsb* self, PlayState* play) {
    if (self->unk_02A4 == 0) {
        if (!CutsceneManager_IsNext(self->unk_BC2, 0)) {
            CutsceneManager_Queue(self->unk_BC2, 1);
            return;
        }
        CutsceneManager_StartWithPlayerCs(self->unk_BC2, &self->actor);
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->unk_02A4 = 1;
        self->unk_02B4 = 1;
    }

    if ((self->unk_02A4 == 1) && (self->unk_0294 <= 0) && (DECR(self->unk_B6C) == 0)) {
        if ((self->animIndex == 26) && FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
            EnBsb_ChangeAnim(self, 27, 0.0f);
            Message_StartTextbox(play, 0x1543, &self->actor);
        }

        if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            Message_CloseTextbox(play);
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALTU_UP);
            EnBsb_ChangeAnim(self, 0, -2.0f);
            self->unk_02A4 = 0;
            self->actionFunc = func_80C0C238;

            if (CutsceneManager_GetCurrentCsId() == self->unk_BC2) {
                CutsceneManager_Stop(self->unk_BC2);
            }

            if (!CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_Queue(self->csId, 1);
            } else {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
                self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
                Flags_SetSwitch(play, self->switchFlag1);
                self->unk_02A4 = 1;
            }
        }
    }
}
}
