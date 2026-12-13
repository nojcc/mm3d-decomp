/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.c.
 * EnJgameTsn_ExplainRules. Its own file, so the reward function stays as it is.
 * MM3D's: IsNext takes 0 and Queue takes 1. Both paths that start the talk tail to
 * EnJgameTsn_SetupTalk. */
#include "game/actors/En_Jgame_Tsn/z_en_jgame_tsn.h"

extern "C" {

void EnJgameTsn_ExplainRules(EnJgameTsn* self, PlayState* play) {
    if (self->actor.csId != CS_ID_NONE) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
            EnJgameTsn_SetupTalk(self);
        } else {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    } else {
        EnJgameTsn_SetupTalk(self);
    }
}
}
