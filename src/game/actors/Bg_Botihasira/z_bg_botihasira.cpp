/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Botihasira/z_bg_botihasira.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; CollisionCheck_SetOC is
 * FUN_002130a4. */
#include "game/actors/Bg_Botihasira/z_bg_botihasira.h"

extern "C" {

#ifdef NON_MATCHING
// BgBotihasira_Update: scheduling. armcc loads the action function before saving self in r4 and sets up
// Collider_UpdateCylinder's first argument after the cosine's constant; declaring self before play leaves only the
// second, and passing thisx to Collider_UpdateCylinder matches, but that alias is chosen only for the registers.
void BgBotihasira_Update(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    BgBotihasira* self = (BgBotihasira*)thisx;

    self->actionFunc(self, play);
    if (self->dyna.actor.params != 0) {
        self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x + (Math_SinS(self->dyna.actor.world.rot.y) * -27.0f);
        self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + (Math_CosS(self->dyna.actor.world.rot.y) * 7.0f);
        Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
        Math_Vec3f_Copy(&self->dyna.actor.world.pos, &self->dyna.actor.home.pos);
    }
}
#endif

// 0x4B1738, mm's BgBotihasira_Draw by the draw slot of the actor's profile (0x65C4BC): draws the model with a
// copy of the actor's matrix.
void FUN_004b1738(Actor* thisx, PlayState* play) {
    BgBotihasira* self = (BgBotihasira*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
} // extern "C"
