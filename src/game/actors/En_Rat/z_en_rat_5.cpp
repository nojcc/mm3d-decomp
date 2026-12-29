/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rat/z_en_rat.c.
 * EnRat_PostDetonation, with EnRat_SetupRevive and EnRat_UpdateRotation inlined. mm's `this` is `self`. MM3D's: the
 * timer is 300 (0x2A56B0; mm's 200), the speed is stored before the flag is cleared (0x2A5764), and the animation is 0
 * by index (0x2A5778). CopyF32 copies a float where the game's bytes copy it through a core register (0x2A56F4 to
 * 0x2A5744). */
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

#ifdef NON_MATCHING
static void EnRat_UpdateRotation(EnRat* self) {
    MtxF mf;

    CopyF32(&mf.mf[0][0], &self->axisLeft.x);
    CopyF32(&mf.mf[1][0], &self->axisLeft.y);
    CopyF32(&mf.mf[2][0], &self->axisLeft.z);

    CopyF32(&mf.mf[0][1], &self->axisUp.x);
    CopyF32(&mf.mf[1][1], &self->axisUp.y);
    CopyF32(&mf.mf[2][1], &self->axisUp.z);

    CopyF32(&mf.mf[0][2], &self->axisForwards.x);
    CopyF32(&mf.mf[1][2], &self->axisForwards.y);
    CopyF32(&mf.mf[2][2], &self->axisForwards.z);

    FUN_002272ec(&mf, &self->actor.world.rot, false);
    self->actor.world.rot.x = -self->actor.world.rot.x;
}

static void EnRat_SetupRevive(EnRat* self) {
    self->hasLostTrackOfPlayer = false;
    self->timer = 300;
    self->stunTimer = 0;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.shape.yOffset = 0.0f;
    self->actor.shape.rot.x = self->actor.home.rot.x;
    self->actor.shape.rot.y = self->actor.home.rot.y;
    self->actor.shape.rot.z = self->actor.home.rot.z;
    EnRat_InitializeAxes(self);
    EnRat_UpdateRotation(self);
    self->actor.speed = 0.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    FUN_0051719c(&self->skelAnime, EN_RAT_ANIM_SPOTTED, 0.0f);
    self->revivePosY = 2666.6667f;
    self->actor.draw = NULL;
    self->actor.shape.shadowDraw = NULL;
    self->actionFunc = EnRat_Revive;
}

// 45 words off: the registers, and 4 bytes more of stack.
void EnRat_PostDetonation(EnRat* self, PlayState* play) {
    if (EN_RAT_GET_TYPE(&self->actor) == EN_RAT_TYPE_OVERWORLD) {
        EnRat_SetupRevive(self);
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif
}
