/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test4/z_en_test4.c.
 * EnTest4_HandleCutscene. `this` is `self`; the cutscene id is play's sCurCsId, tested with < 0 and >= 0 (0x38593C,
 * 0x3859DC). MM3D's: the scene runs for the cutscene's length, 90 at least (0x385964 to 0x385974) and 90 without one
 * (0x385988), where mm has 60; the crow or dog is heard at 15 (0x3858D4; mm's 10), both by Audio_PlaySfx (0x3859A8);
 * the time is also kept in unk_036A2 (0x38590C); and the HUD is shown again, after EVENTINF_17 is cleared, only once
 * WEEKEVENTREG_59_04 is set (0x3859E0 to 0x385A0C). */
#include "game/actors/En_Test4/z_en_test4.h"

extern "C" {

void EnTest4_HandleCutscene(EnTest4* self, PlayState* play) {
    if (!self->transitionCsTimer) {
        if (play->sCurCsId >= 0) {
            if (!CutsceneManager_IsNext(play->sCurCsId, 0)) {
                CutsceneManager_Queue(play->sCurCsId, 1);
            } else {
                CutsceneManager_Start(play->sCurCsId, &self->actor);
                self->transitionCsTimer = 1;
                self->unk_208 = CutsceneManager_GetLength(play->sCurCsId);
                self->unk_208 = (self->unk_208 > 90) ? self->unk_208 : 90;
            }
        } else {
            self->transitionCsTimer = 1;
            self->unk_208 = 90;
        }
    } else if (self->transitionCsTimer < self->unk_208) {
        self->transitionCsTimer++;
        if (self->transitionCsTimer == 15) {
            if (self->daytimeIndex == THREEDAY_DAYTIME_NIGHT) {
                Audio_PlaySfx(NA_SE_EV_CHICKEN_CRY_M);
            } else {
                Audio_PlaySfx(NA_SE_EV_DOG_CRY_EVENING);
            }
        }
        if (self->transitionCsTimer == self->unk_208) {
            Player* player = GET_PLAYER(play);

            gCommonData.save.time += CLOCK_TIME_MINUTE;
            gCommonData.unk_036A2 = gCommonData.save.time;
            self->prevTime = CURRENT_TIME;
            play->numSetupActors = -play->numSetupActors;
            player->stateFlags1 &= ~PLAYER_STATE1_200;
        }
    } else {
        self->actionFunc = FUN_0058aff8;
        if (self->daytimeIndex == THREEDAY_DAYTIME_NIGHT) {
            self->daytimeIndex = THREEDAY_DAYTIME_DAY;
        } else {
            self->daytimeIndex = THREEDAY_DAYTIME_NIGHT;
        }

        if (play->sCurCsId >= 0) {
            CutsceneManager_Stop(play->sCurCsId);
        }

        CLEAR_EVENTINF(EVENTINF_17);
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_59_04)) {
            gCommonData.hudVisibility = HUD_VISIBILITY_IDLE;
            Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
        }
    }
}
}
