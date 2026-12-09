/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wdhand/z_en_wdhand.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the limbs' swing
 * runs on 30-frame steps (mm: 20) with a period of M_PIf / 60 (mm: M_PIf / 40), and EnWdhand_ReturnToIdle resets
 * the timer to 120 (mm: 80), as does EnWdhand_SetupIdle; all scaled to 30 frames a second. EnWdhand_SetupIdle
 * sets globalLimbScaleFactor before actionFunc (mm: after). EnWdhand_GetLimbXRotation is static and inlined; the
 * skeleton update is FUN_004cfab0.
 */
#include "game/actors/En_Wdhand/z_en_wdhand.h"

extern "C" {

static s16 EnWdhand_GetLimbXRotation(EnWdhand* self, s32 limbIndex) {
    return self->limbRotations[limbIndex].z * Math_SinF((self->timer - limbIndex * 30) * (M_PIf / 60));
}

void EnWdhand_ReturnToIdle(EnWdhand* self, PlayState* play) {
    s32 i;
    s32 allStepsDone;

    FUN_004cfab0(&self->skelAnime);

    self->timer--;

    allStepsDone = Math_ScaledStepToS(&self->limbRotations[0].x, EnWdhand_GetLimbXRotation(self, 0), 0x200);

    for (i = 1; i < ARRAY_COUNT(self->limbRotations); i++) {
        allStepsDone &= Math_ScaledStepToS(&self->limbRotations[i].x, EnWdhand_GetLimbXRotation(self, i), 0x300);
        if (self->timer == 30 * i) {
            self->limbRotations[i].z = Rand_S16Offset(0x1800, 0x1000);
        }
    }

    if (self->timer == 0) {
        self->timer = 120;
        self->limbRotations[0].z = Rand_S16Offset(0x1800, 0x1000);
    }

    Math_StepToF(&self->globalLimbScaleFactor, 1.0f, 0.05f);

    if (allStepsDone) {
        EnWdhand_SetupIdle(self);
    }
}

void EnWdhand_SetupIdle(EnWdhand* self) {
    s32 i;

    Animation_MorphToLoop(&self->skelAnime, DEXIHAND_ANIM_IDLE, -5.0f);

    if (self->actionFunc != EnWdhand_ReturnToIdle) {
        self->timer = 120;
        self->limbRotations[0].y = Rand_Next() >> 16;

        for (i = 1; i < ARRAY_COUNT(self->limbRotations); i++) {
            self->limbRotations[i].y = self->limbRotations[i - 1].y + (s32)Rand_ZeroFloat(0x2000) + 0x8000;
        }

        for (i = 0; i < ARRAY_COUNT(self->limbRotations); i++) {
            self->limbRotations[i].z = Rand_S16Offset(0x1800, 0x1000);
        }
    }

    for (i = 0; i < ARRAY_COUNT(self->limbRotations); i++) {
        self->limbRotations[i].x = EnWdhand_GetLimbXRotation(self, i);
    }

    self->globalLimbScaleFactor = 1.0f;
    self->actionFunc = EnWdhand_Idle;
}

} // extern "C"
