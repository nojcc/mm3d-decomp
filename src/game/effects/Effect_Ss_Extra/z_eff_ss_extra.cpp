/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_Extra/z_eff_ss_extra.c and .h. Function body as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and the minigame points, a PlayState field here (mm's interfaceCtx is not laid
 * out). sScores, the first of the file's statics, is placed at its address (symbols/data.csv). */
#include "global.h"

#define EXTRA_SCORE_30 30
#define EXTRA_SCORE_60 60
#define EXTRA_SCORE_100 100

#define rObjectSlot regs[0]
#define rTimer regs[1]
#define rScoreIndex regs[2]
#define rScale regs[3]

extern "C" {

static s16 sScores[] = { EXTRA_SCORE_30, EXTRA_SCORE_60, EXTRA_SCORE_100 };

void EffectSsExtra_Update(PlayState* play, u32 index, EffectSs* self) {
    if (self->rTimer != 0) {
        self->rTimer--;
    } else {
        self->velocity.y = 0.0f;
    }

    if (self->rTimer == 1) {
        play->interfaceCtx.minigamePoints = sScores[self->rScoreIndex];
    }
}
}
