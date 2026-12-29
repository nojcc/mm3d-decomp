/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Dharma/z_bg_ikana_dharma.c.
 * BgIkanaDharma_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Bg_Ikana_Dharma/z_bg_ikana_dharma.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the collision mesh comes from FUN_00334434. 34 words off: the order
// of the model's arguments (0x4B317C), and the registers of the loop (0x4B31F4).
static inline void BgIkanaDharma_SetupWaitForHit(BgIkanaDharma* self) {
    self->actionFunc = BgIkanaDharma_WaitForHit;
    self->dyna.actor.speed = 0.0f;
}

void BgIkanaDharma_Init(Actor* thisx, PlayState* play) {
    BgIkanaDharma* self = (BgIkanaDharma*)thisx;

    if (Flags_GetSwitch(play, 35)) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    Actor_ProcessInitChain(&self->dyna.actor, D_0065D3CC);
    self->dyna.actor.scale.x = 0.3f;
    self->dyna.actor.scale.y = 0.1f;
    self->dyna.actor.scale.z = 0.3f;
    self->model = func_003B9C2C(&self->dyna.actor, play, 6, 1);
    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, (struct CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 2));
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->dyna.actor, &D_0065D394);
    if (!BGIKANADHARMA_IS_CHILD(&self->dyna.actor)) {
        f32 segmentY = self->dyna.actor.world.pos.y;
        s32 numSegments = BGIKANADHARMA_NUM_SEGMENTS(&self->dyna.actor);
        s32 i;

        for (i = 0; i < numSegments; i++) {
            segmentY += 60.0f;
            if (i == numSegments - 1) {
                segmentY += 1.0f;
            }
            Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_IKANA_DHARMA, self->dyna.actor.world.pos.x,
                                          segmentY, self->dyna.actor.world.pos.z, self->dyna.actor.shape.rot.x,
                                          self->dyna.actor.shape.rot.y, self->dyna.actor.shape.rot.z,
                                          BGIKANADHARMA_PARAMS(0, true, 0), self->dyna.actor.csId,
                                          self->dyna.actor.halfDaysBits, NULL, 1);
        }

        self->dyna.actor.bgCheckFlags |= 1;
    }

    if (((s32)self->dyna.actor.world.pos.y & 1) && BGIKANADHARMA_IS_CHILD(&self->dyna.actor)) {
        self->dyna.actor.world.pos.y -= 1.0f;
        self->unk_270 = 1;
    } else {
        self->unk_270 = 0;
    }

    BgIkanaDharma_SetupWaitForHit(self);
}
#endif
}
