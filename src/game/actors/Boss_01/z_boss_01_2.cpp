/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c:
 * Boss01_Damaged. A unit of its own: z_boss_01.cpp defines Boss01_SpawnDustAtFeet under NON_MATCHING, and this
 * function calls it out of line. MM3D's: the update is FUN_004cfab0, OnFrame is FUN_004cfac0(skel, endFrame, 2/3),
 * the loop animation is index 0x1B, a byte at 0x2A5 is cleared, and Boss01_SetupJump's third argument is 2
 * (mm: false). */
#include "game/actors/Boss_01/z_boss_01.h"

#define TIMER_CURRENT_ACTION 0
#define ODOLWA_ANIM_DAMAGED_LOOP 0x1B

extern "C" {

#ifdef NON_MATCHING
// 2 words off, same size: the zero stored to skelAnime.unk_89 stays in r0, where the game keeps it in r2
// so r0 can take the timer offset next.
void Boss01_Damaged(Boss01* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)ODOLWA_ANIM_DAMAGED_LOOP,
                              self->animMorphFrames2);
        self->animEndFrame = 1000.0f;
        self->skelAnime.unk_89 = 0;
    }
    if (self->timers[TIMER_CURRENT_ACTION] == 0) {
        Boss01_SetupJump(self, play, 2);
    }
    Boss01_SpawnDustAtFeet(self, play, 1);
}
#endif
}
