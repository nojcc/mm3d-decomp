/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_05/z_boss_05.c.
 * FUN_002aa524 (0x2AA524) is mm's Boss05_WalkingHead_Transform with Boss05_WalkingHead_SetupIdle inlined. `this` is
 * `self`; animations are MM3D's indices; the skeleton is updated through FUN_004cfab0 (0x2AA534), FUN_00281d48 is the
 * action set, and the timer is 1.5 times as long (0x2AA5C4 to 0x2AA5FC), written as in FUN_00281c84. */
#include "global.h"
#include "game/actors/Boss_05/z_boss_05.h"

extern "C" {

void FUN_002aa524(Boss05* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachS(&self->dyna.actor.shape.rot.x, 0, 2, 0x400);
    Math_ApproachS(&self->dyna.actor.shape.rot.z, 0, 2, 0x400);
    Math_ApproachF(&self->unk_07A8, 1.0f, 1.0f, 0.5f);
    Math_ApproachF(&self->unk_07AC, 1.0f, 1.0f, 0.14f);

    if (self->unk_07AC == 1.0f) {
        self->actionFunc = FUN_00281d48;
        Animation_MorphToLoop(&self->skelAnime, 8, -10.0f);
        self->timers[0] = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EN_MIZUBABA1_MOUTH);
    }
}
}
