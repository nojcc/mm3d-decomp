/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * EnEgol_Wait, with EnEgol_SetupStand inlined. `this` is `self`. MM3D's: it plays the step's sound at frame 4, tested
 * at 2/3 speed, and the player may not be more than 10 below. */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

#ifdef NON_MATCHING
// About 16 words off: the order of the tests' loads.
static void EnEgol_SetupStand(EnEgol* self) {
    EnEgol_ChangeAnim(self, EYEGORE_ANIM_STAND);
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
    self->action = EYEGORE_ACTION_STAND;
    Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_STAND);
    self->actionFunc = EnEgol_Stand;
}

void EnEgol_Wait(EnEgol* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    s16 angleToFacing = self->actor.shape.rot.y - self->actor.yawTowardsPlayer;
    Player* player;

    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
    }

    player = GET_PLAYER(play);
    if ((curFrame >= self->animEndFrame) && (ABS_ALT(angleToFacing) < 0x3000) &&
        (self->actor.xzDistToPlayer < self->wakeupRange) &&
        (player->actor.world.pos.y - self->actor.world.pos.y >= -10.0f)) {
        EnEgol_SetupStand(self);
    }
}
#endif
}
