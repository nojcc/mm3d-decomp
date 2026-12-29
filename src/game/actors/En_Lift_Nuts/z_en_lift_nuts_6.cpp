/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * EnLiftNuts_RunGame, with EnLiftNuts_SetupEndGame inlined. `this` is `self`; FUN_0045ac50 is mm's EnLiftNuts_EndGame.
 * The comma expressions are mm's: it writes the timer's out, and its CURRENT_DAY has the other. */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"

extern "C" {

#ifdef NON_MATCHING
// About 47 words off: registers, and the order the timer states are addressed in.
static void EnLiftNuts_SetupEndGame(EnLiftNuts* self, PlayState* play) {
    Audio_PlaySfx(NA_SE_SY_FOUND);
    self->timer = 0;
    gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_6;
    self->actionFunc = FUN_0045ac50;
}

void EnLiftNuts_RunGame(EnLiftNuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (((player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (player->actor.floorBgId == BG_ACTOR_MAX) &&
         (player->actor.world.pos.y < 20.0f)) ||
        (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] >= SECONDS_TO_TIMER(120))) {
        player->stateFlags1 |= PLAYER_STATE1_20;
        Flags_SetSwitch(play, 0x41);
        EnLiftNuts_SetupEndGame(self, play);
    }

    if (*self->minigameScore == (ENGAMELUPY_POINTS * 6)) {
        player->stateFlags1 |= PLAYER_STATE1_20;

        if (((void)0, gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2]) <
            gCommonData.save.dekuPlaygroundHighScores[(((void)0, gCommonData.save.day) % 5) - 1]) {
            Flags_SetSwitch(play, 0x40);
        }
        Flags_SetSwitch(play, 0x41);
        EnLiftNuts_SetupEndGame(self, play);
    }
}
#endif
}
