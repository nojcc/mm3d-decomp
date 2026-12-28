/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Numa_Hana/z_bg_numa_hana.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: BgNumaHana_RaiseFlower
 * inlines BgNumaHana_UpdateSettleRotation and BgNumaHana_SetupOpenedIdle (static here), and the settle angle steps by
 * 0x21DB a frame (mm 0x32C8, 20 fps to 30 fps). DynaPoly_EnableCollision and DynaPoly_DisableCollision are
 * FUN_004e9810 and FUN_004d66a0. BgNumaHana_ClosedIdle inlines BgNumaHana_SetupUnfoldInnerPetals and passes 0 and 1
 * to CutsceneManager_IsNext and CutsceneManager_Queue. */
#include "game/actors/Bg_Numa_Hana/z_bg_numa_hana.h"

extern "C" {

#ifdef NON_MATCHING
// 18 words off: armcc swaps r5 and r7 (&settleRotZ and &settleAngle) and loads BgNumaHana_OpenedIdle into r0 where
// the game uses r1. MM3D clears settleScale after settleAngle (mm: last).
static void BgNumaHana_UpdateSettleRotation(s16* settleRotZ, s16* settleAngle, f32* settleScale, f32 scaleStep) {
    *settleAngle += 0x21DB;
    Math_StepToF(settleScale, 0.0f, scaleStep);
    *settleRotZ += TRUNCF_BINANG(Math_SinS(*settleAngle) * *settleScale);
}

static void BgNumaHana_SetupOpenedIdle(BgNumaHana* self) {
    self->actionFunc = BgNumaHana_OpenedIdle;
}

void BgNumaHana_RaiseFlower(BgNumaHana* self, PlayState* play) {
    s32 pad;
    DynaPolyActor* child;

    BgNumaHana_UpdateSettleRotation(&self->settleRotZ, &self->settleAngle, &self->settleScale, 10.0f);
    self->petalRotZ = self->innerPetalRotZ + self->settleRotZ;
    Math_StepToS(&self->flowerAngularVelocity, 0x111, 0xA);
    self->dyna.actor.shape.rot.y += self->flowerAngularVelocity;
    Math_StepToF(&self->dyna.actor.velocity.y, 3.0f, 0.3f);

    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 210.0f,
                     self->dyna.actor.velocity.y)) {
        child = (DynaPolyActor*)self->dyna.actor.child;

        // Swaps out the "closed" flower collision for the "opened" collision.
        FUN_004e9810(play, &play->colCtx.dyna, child->bgId);
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);

        self->petalRotZ = 0x2000;
        self->innerPetalRotZ = 0x2000;
        self->innerPetalAngularVelocityZ = 0;
        self->settleRotZ = 0;
        self->settleAngle = 0;
        self->settleScale = 0.0f;
        self->outerPetalRotZ = -0x4000;
        self->outerPetalAngularVelocityZ = 0;
        self->flowerAngularVelocity = 0x147;

        CutsceneManager_Stop(self->dyna.actor.csId);
        BgNumaHana_SetupOpenedIdle(self);
    }

    BgNumaHana_UpdatePetalPosRots(self);
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_FLOWER_ROLLING);
}
#endif

void BgNumaHana_ClosedIdle(BgNumaHana* self, PlayState* play) {
    if (self->fire.state != FIRE_STATE_NOT_LIT) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_FLAME_IGNITION);
        if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
            SET_WEEKEVENTREG(WEEKEVENTREG_12_01);
            Flags_SetSwitch(play, BG_NUMA_HANA_SWITCH_FLAG(&self->dyna.actor));
            self->actionFunc = BgNumaHana_UnfoldInnerPetals;
            self->transitionTimer = 0;
        } else {
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
        }
    }
}

#ifdef NON_MATCHING
// 14 words off: armcc copies self into r4 before the stores and uses r0 for self + 0x400; the game does the stores
// through r0 and r1 and copies self into r4 just before the call.
void BgNumaHana_OpenedIdle(BgNumaHana* self, PlayState* play) {
    self->dyna.actor.shape.rot.y += self->flowerAngularVelocity;
    self->petalRotZ = self->innerPetalRotZ + self->settleRotZ;
    BgNumaHana_UpdatePetalPosRots(self);
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_FLOWER_ROLLING);
}
#endif
}
