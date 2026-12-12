/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Numa_Hana/z_bg_numa_hana.c.
 * BgNumaHana_UnfoldInnerPetals in its own unit: z_bg_numa_hana.cpp's copy of the settle helper is inside
 * NON_MATCHING. The settle helper and BgNumaHana_SetupUnfoldOuterPetals are inlined. The outer petals start
 * once the timer is past 15 (mm tests 11). The settle stores are the scale, then the two angles. */
#include "game/actors/Bg_Numa_Hana/z_bg_numa_hana.h"

extern "C" {

static void BgNumaHana_UpdateSettleRotation(s16* settleRotZ, s16* settleAngle, f32* settleScale, f32 scaleStep) {
    *settleAngle += 0x21DB;
    Math_StepToF(settleScale, 0.0f, scaleStep);
    *settleRotZ += TRUNCF_BINANG(Math_SinS(*settleAngle) * *settleScale);
}

static void BgNumaHana_SetupUnfoldOuterPetals(BgNumaHana* self) {
    self->actionFunc = BgNumaHana_UnfoldOuterPetals;
    self->transitionTimer = 0;
}

void BgNumaHana_UnfoldInnerPetals(BgNumaHana* self, PlayState* play) {
    Math_StepToS(&self->innerPetalAngularVelocityZ, 240, 14);
    if (Math_ScaledStepToS(&self->innerPetalRotZ, 0x2000, self->innerPetalAngularVelocityZ)) {
        if (self->transitionTimer > 15) {
            BgNumaHana_SetupUnfoldOuterPetals(self);
        } else {
            if (self->transitionTimer <= 0) {
                self->settleScale = 420.0f;
                self->settleRotZ = 0;
                self->settleAngle = 0;
                Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_FLOWERPETAL_STOP);
            }
            self->transitionTimer++;
        }
    } else {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_FLOWERPETAL_MOVE);
    }

    BgNumaHana_UpdateSettleRotation(&self->settleRotZ, &self->settleAngle, &self->settleScale, 20.0f);
    self->petalRotZ = self->innerPetalRotZ + self->settleRotZ;
    BgNumaHana_UpdatePetalPosRots(self);
}
}
