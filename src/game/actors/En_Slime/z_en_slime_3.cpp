/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Slime/z_en_slime.c.
 * EnSlime_SpawnIceBlock in its own unit: defining it in z_en_slime.cpp reschedules the functions already
 * matched there. The colour filter is 15 frames (mm's 10). EnSlime_SetupIceBlock and EnSlime_SetupIdle are
 * inlined; the idle timer is 40 (mm's 25) and the speed is stored before it. The failed spawn stores the
 * gravity before the attention flag. wobbleRot is mm's iceBlockSnapPos: the two share one Vec3f. */
#include "game/actors/En_Slime/z_en_slime.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off, same size. The step, the spawn and the pool match. On the failed spawn, 255 stays in r2 and the
// collider byte in r3, and 0.0 is loaded into s1; the game uses r0, r1 and s0, and moves the timer of 40 up
// before the flag store.
void EnSlime_SpawnIceBlock(EnSlime* self, PlayState* play) {
    s32 stepCheck;

    stepCheck = Math_StepToF(&self->actor.world.pos.x, self->wobbleRot.x, 10.0f);
    stepCheck &= Math_StepToF(&self->actor.world.pos.z, self->wobbleRot.z, 10.0f);

    self->actor.colorFilterTimer = 15;
    if (stepCheck) {
        self->actor.child =
            Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_OBJ_ICEBLOCK, self->actor.world.pos.x,
                               self->actor.world.pos.y + 30.0f, self->actor.world.pos.z, 0, 0, 0, 0);
        if (self->actor.child != NULL) {
            self->actor.child->csId = self->actor.csId;
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            self->actionFunc = EnSlime_IceBlock;
        } else {
            self->actor.colorFilterTimer = 0;
            self->collider.base.acFlags |= AC_ON;
            self->iceBlockTimer = ICE_BLOCK_UNUSED;
            self->actor.gravity = -2.0f;
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.speed = 0.0f;
            self->timer = 40;
            self->actionFunc = EnSlime_Idle;
        }
    }
}
#endif
}
