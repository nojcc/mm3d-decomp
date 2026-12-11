/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Boss01_Dazed in its own unit. The skeleton update is FUN_004cfab0, MM3D's SkelAnime_Update.
 * NA_SE_EN_COMMON_WEAKENED already has SFX_FLAG folded in. */
#include "game/actors/Boss_01/z_boss_01.h"

#define TIMER_CURRENT_ACTION 0
#define ODOLWA_WAIT_RANDOM 100

extern "C" {

void Boss01_Dazed(Boss01* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_WEAKENED);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.5f);
    if (self->timers[TIMER_CURRENT_ACTION] == 0) {
        Boss01_SetupWait(self, play, ODOLWA_WAIT_RANDOM);
    }
    self->canGuardOrEvade = false;
    Boss01_SpawnDustAtFeet(self, play, 1);
}
}
