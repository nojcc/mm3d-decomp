/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_StartBatSwarm, which EnDeath_ApproachPlayer sets as in mm (0x53BE10). `this` is `self`. EnDeath_SetupBatSwarm
 * is static: MM3D inlines it. MM3D's: the skeleton's unk_89 is cleared first (0x33595C), and the speed is cleared
 * before actionFunc is set (0x3359F8), mm after it; and there are 15 minideaths, mm's 20 (0x335974 to 0x3359F0). The
 * animation is an index (0x335964). FUN_004cfab0 is SkelAnime_Update and FUN_00512ba4 Animation_PlayLoop. */
#include "game/actors/En_Death/z_en_death.h"
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

static void EnDeath_SetupBatSwarm(EnDeath* self) {
    s32 i;

    SkelAnime_SetUnk89(&self->skelAnime, false);
    FUN_00512ba4(&self->skelAnime, 2);

    for (i = 0; i < ARRAY_COUNT(self->miniDeaths); i++) {
        self->miniDeaths[i]->actor.params = MINIDEATH_ACTION_SWARM;
    }

    self->actor.speed = 0.0f;
    self->actionFunc = EnDeath_BatSwarm;
}

void EnDeath_StartBatSwarm(EnDeath* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 8, 0x1000, 0x100);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 5.0f);

    if (FUN_004cfab0(&self->skelAnime)) {
        play->lightSettingOverride = 27;
        EnDeath_SetupBatSwarm(self);
    }
}
}
