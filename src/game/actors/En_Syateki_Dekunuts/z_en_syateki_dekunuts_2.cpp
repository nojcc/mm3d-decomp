/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.c.
 * EnSyatekiDekunuts_BonusLookAround. `this` is `self`.
 * MM3D's: the burrow setup is inlined, as in z_en_syateki_dekunuts.cpp, and the look timer increments while it is
 * under 17 (mm's test is <= 10). */
#include "game/actors/En_Syateki_Dekunuts/z_en_syateki_dekunuts.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

#ifdef NON_MATCHING
static void EnSyatekiDekunuts_SetupBurrow(EnSyatekiDekunuts* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiDekunutsAnimationInfo, SG_DEKU_ANIM_BURROW);
    self->actionFunc = EnSyatekiDekunuts_Burrow;
}

// 8 off, two long. The burrow setup, the state test and the timer cap match. The minigame timer is reached from
// gCommonData plus an offset, where the game loads &timerCurTimes[MINIGAME_1] from the pool.
void EnSyatekiDekunuts_BonusLookAround(EnSyatekiDekunuts* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if ((gCommonData.timerCurTimes[TIMER_ID_MINIGAME_1] <= SECONDS_TO_TIMER(0)) ||
        (syatekiMan->shootingGameState != SG_GAME_STATE_RUNNING)) {
        EnSyatekiDekunuts_SetupBurrow(self);
    }

    if (self->timer < 17) {
        self->timer++;
    }
}
#endif
}
