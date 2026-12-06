/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_Solder_Srch_Ball/z_eff_ss_solder_srch_ball.c.
 * Function body unchanged, except that `this` is `self` in C++ as in zeldaret/oot3d. */
#include "global.h"

#define rFlags regs[0]

#define SOLDERSRCHBALL_SMALL_DETECT_RADIUS (1 << 1)

extern "C" {

void EffectSsSolderSrchBall_Update(PlayState* play, u32 index, EffectSs* self) {
    s32 pad;
    f32 diffX;
    f32 diffY;
    f32 diffZ;
    s16* playerDetected = (s16*)self->actor;
    Player* player = GET_PLAYER(play);

    diffX = player->actor.world.pos.x - self->pos.x;
    diffY = player->actor.world.pos.y - self->pos.y;
    diffZ = player->actor.world.pos.z - self->pos.z;

    if (self->rFlags >= SOLDERSRCHBALL_SMALL_DETECT_RADIUS) {
        if ((sqrtf(SQ(diffX) + SQ(diffZ)) < 10.0f) && (sqrtf(SQ(diffY)) < 10.0f)) {
            *playerDetected = true;
        }
    } else if (!BgCheck_SphVsFirstWall(&play->colCtx, &self->pos, 30.0f)) {
        if ((sqrtf(SQ(diffX) + SQ(diffZ)) < 40.0f) && (sqrtf(SQ(diffY)) < 80.0f)) {
            *playerDetected = true;
        }
    } else if (self->life > 1) {
        self->life = 1;
    }
}
}
