/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Toto/z_en_toto.c.
 * EnToto_HandleTalk_SoundCheck_EndWindFishCutscene in its own unit: defining it in z_en_toto.cpp reschedules
 * the functions already matched there. The ballad is 0x01000084 once every form has played and 0x01000083
 * otherwise; mm tests one sequence. EnToto_SetupTalk_StartAdditionalCutscene is inlined, and Queue takes 1. */
#include "game/actors/En_Toto/z_en_toto.h"

#define NA_BGM_BALLAD_OF_THE_WIND_FISH 0x01000084
#define NA_BGM_BALLAD_OF_THE_WIND_FISH_PARTIAL 0x01000083

extern "C" {

s32 EnToto_HandleTalk_SoundCheck_EndWindFishCutscene(EnToto* self, PlayState* play) {
    u32 seqId;

    if (self->windFishFormsPlayed == WIND_FISH_PLAYED_ALL) {
        seqId = NA_BGM_BALLAD_OF_THE_WIND_FISH;
    } else {
        seqId = NA_BGM_BALLAD_OF_THE_WIND_FISH_PARTIAL;
    }

    if (DECR(self->timer) == 0) {
        Actor* actor;

        if (!Audio_IsSequencePlaying(seqId)) {
            actor = &GET_PLAYER(play)->actor;
            actor = actor->next;
            while (actor != NULL) {
                Actor_Kill(actor);
                actor = actor->next;
            }
            if (self->spotlights != NULL) {
                Actor_Kill(self->spotlights);
            }

            Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_69);

            if (self->windFishFormsPlayed == WIND_FISH_PLAYED_ALL) {
                if (CURRENT_DAY == 1) {
                    SET_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_1);
                } else {
                    SET_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_2);
                }
            } else {
                s8 prevCsId = self->csId;

                self->csId = CutsceneManager_GetAdditionalCsId(prevCsId);
                CutsceneManager_Queue(self->csId, 1);
                CutsceneManager_Stop(prevCsId);
            }
            return 1;
        }
    }
    return 0;
}
}
