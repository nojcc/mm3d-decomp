/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. func_80ADF608 is static: MM3D inlines it into func_80ADF520, whose
 * timer of 75 is mm's 50 scaled for 30 frames a second. MM3D's timers count down to zero or below, where mm tests for
 * TIMER_STATE_OFF. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

#ifdef NON_MATCHING
// func_80ADF520: 15 words off, 2 instructions long. MM3D loads the minigame timer's address whole from the literal pool
// (0x778748); armcc here reaches it from gCommonData with an offset in a register.
static void func_80ADF608(EnTakaraya* self, PlayState* play) {
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
    self->unk2AD = true;
    self->actionFunc = func_80ADF654;
}

void func_80ADF520(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (!Play_InCsMode(play)) {
        if (Flags_GetTreasure(play, self->actor.params)) {
            Flags_SetSwitch(play, self->formSwitchFlag);
            play->actorCtx.sceneFlags.chest &= ~TAKARAYA_GET_TREASURE_FLAG(&self->actor);
            self->timer = 0;
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_6;
            func_80ADF608(self, play);
        } else if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] <= 0) {
            self->timer = 75;
            Message_StartTextbox(play, 0x77D, &self->actor);
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
            func_80ADF608(self, play);
        }
    }
}
#endif
}
