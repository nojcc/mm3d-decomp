/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * EnLiftNuts_StartGame, in its own unit. MM3D's: sMinigameState is PlayState's, at 0xF020, so the
 * inlined EnLiftNuts_MinigameState(MODE_SET, RUNNING) is that store (the mode test folds away).
 * SET_EVENTINF(EVENTINF_34) is eventInf[3] bit 0x10. */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

#define EVENTINF_34 0x34
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

extern "C" {

void EnLiftNuts_StartGame(EnLiftNuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->stateFlags3 & PLAYER_STATE3_200) {
        self->actor.speed = 2.0f;
        SET_EVENTINF(EVENTINF_34);
        Interface_StartTimer(TIMER_ID_MINIGAME_2, 0);
        play->sEnLiftNutsMinigameState = ENLIFTNUTS_MINIGAME_STATE_RUNNING;
        Actor_PlaySfx(&self->actor, NA_SE_SY_FOUND);
        self->actionFunc = EnLiftNuts_RunGame;
    }
}
}
