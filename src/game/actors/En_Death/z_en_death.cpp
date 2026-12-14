/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_BatSwarm. `this` is `self`. The skeleton update is FUN_004cfab0. The approach starts at
 * params >= 3 (mm's >= 5). */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void EnDeath_BatSwarm(EnDeath* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 8, 0x1000, 0x100);
    FUN_004cfab0(&self->skelAnime);

    if (self->actor.params >= 3) {
        play->lightSettingOverride = 26;
        EnDeath_SetupApproachPlayer(self);
    }
}
}
