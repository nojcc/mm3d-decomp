/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * func_80BBB4CC in its own unit. `this` is `self`. func_80BBB414 is inlined: the skeleton update is
 * FUN_004cfab0, and both animations morph by -5 with skipIfPlaying set. IsNext's second argument is 0
 * and Queue's is 1. */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

static void func_80BBB414(EnZos* self, PlayState* play) {
    s32 cueChannel;
    s16 cueId;

    FUN_004cfab0(&self->skelAnime);
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_501)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_501);
        cueId = play->csCtx.actorCues[cueChannel]->id;
        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    EnZos_ChangeAnim(self, EN_ZOS_ANIM_LEAN_ON_KEYBOARD_AND_SIGH, ANIMMODE_LOOP, true, -5.0f);
                    break;

                case 2:
                    EnZos_ChangeAnim(self, EN_ZOS_ANIM_SLOW_PLAY, ANIMMODE_LOOP, true, -5.0f);
                    break;
            }
        }
    }
}

void func_80BBB4CC(EnZos* self, PlayState* play) {
    func_80BBB414(self, play);
    if ((self->actor.csId != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() != self->actor.csId)) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->actor.csId, 1);
        } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
            self->actor.csId = CS_ID_NONE;
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}
}
