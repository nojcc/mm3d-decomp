/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Town_RunGame is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: sModFromLosingTime is in the play state. About 80 words off: the game reads the two halves of the
// timer together (0x3BA634).
static const s32 sOctorokFlagsPerWave[] = {
    0x111,   0x650,   0x10025, 0x11011, 0x984, 0x4050,  0x10211, 0x22015,
    0x26984, 0x12852, 0x11999, 0x22895, 0x56A, 0x2A451, 0x4115,
};

void EnSyatekiMan_Town_RunGame(EnSyatekiMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 timer = (((void)0, gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1]) * 0.1f) + 1.0f;

    if (timer <= 750) {
        s32 waveTimer;

        if (play->sModFromLosingTime == 0) {
            waveTimer = ((void)0, gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1]) % 500;
        } else {
            waveTimer = (((void)0, gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1]) + 250) % 500;
        }

        if (waveTimer < 100) {
            self->octorokState = 120;
        }

        if (self->lastHitOctorokType != 0) {
            if (self->lastHitOctorokType == 2) {
                gCommonData.timerTimeLimits[TIMER_ID_MINIGAME_1] -= 250;
                play->sModFromLosingTime = (play->sModFromLosingTime + 25) % 50;
            }

            self->lastHitOctorokType = 0;
        }

        if (self->octorokState == 0) {
            self->octorokState++;
        }

        if ((play->sModFromLosingTime == (timer % 50)) && (self->octorokState >= SG_OCTO_STATE_INITIAL)) {
            if (self->flagsIndex < ARRAY_COUNT(sOctorokFlagsPerWave)) {
                self->octorokFlags = sOctorokFlagsPerWave[self->flagsIndex++];
                Actor_PlaySfx(&self->actor, NA_SE_SY_FOUND);
                self->octorokState = 0;
            }
        }

        if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1] <= 0) {
            self->flagsIndex = 0;
            self->octorokState = 120;
            gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1] = 0;
            gCommonData.timerStates[TIMER_ID_MINIGAME_1] = TIMER_STATE_STOP;
            player->stateFlags1 |= PLAYER_STATE1_20;
            play->sModFromLosingTime = 0;
            self->actor.draw = FUN_004cd03c;
            FUN_003db6a8();
            self->actionFunc = EnSyatekiMan_Town_EndGame;
        }
    }
}
#endif
}
