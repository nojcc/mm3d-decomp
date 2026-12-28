/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Dust/z_eff_dust.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * 30 fps: each frame func_80918D64 adds 0.05f * 2 / 3 to a particle's distanceTraveled (mm's 0.05f) and
 * func_80918FE4 adds 0.03f * 2 / 3 (mm's 0.03f), and both then clamp it to 1.0f, which mm does not.
 * FUN_003f2d90 and FUN_003f2d88 are mm's EffDust_Update and EffDust_Draw by the update and draw slots of the actor's
 * profile (0x66BBFC). */
#include "game/actors/Eff_Dust/z_eff_dust.h"

extern "C" {

void func_80918D64(EffDust* self, PlayState* play) {
    s16 theta;
    s16 phi;
    s32 i;
    s32 j;
    f32* distanceTraveled = self->distanceTraveled;

    for (i = 0; i < ARRAY_COUNT(self->distanceTraveled); i++) {
        if (*distanceTraveled < 1.0f) {
            *distanceTraveled += 0.05f * 2.0f / 3.0f;
        }
        if (*distanceTraveled > 1.0f) {
            *distanceTraveled = 1.0f;
        }
        distanceTraveled++;
    }

    if (self->actor.home.rot.z != 0) {
        for (j = 0; j < 3; j++) {
            i = self->index & 0x3F;
            if (self->distanceTraveled[i] >= 1.0f) {
                // Spherical coordinate system.
                phi = Rand_CenteredFloat(0x10000);
                theta = Rand_ZeroFloat(0x1000);
                self->initialPositions[i].x = -(f32)self->actor.home.rot.z * Math_CosS(phi) * Math_CosS(theta);
                self->initialPositions[i].y = -(f32)self->actor.home.rot.z * Math_SinS(phi) * Math_CosS(theta);
                self->initialPositions[i].z = -(f32)self->actor.home.rot.z * Math_SinS(theta);
                self->distanceTraveled[i] = 0.0f;
                self->index++;
            }
        }
    }
}

void func_80918FE4(EffDust* self, PlayState* play) {
    s16 theta;
    s16 phi;
    f32* distanceTraveled = self->distanceTraveled;
    s32 i;
    s32 j;

    for (i = 0; i < ARRAY_COUNT(self->distanceTraveled); i++) {
        if (*distanceTraveled < 1.0f) {
            *distanceTraveled += 0.03f * 2.0f / 3.0f;
        }
        if (*distanceTraveled > 1.0f) {
            *distanceTraveled = 1.0f;
        }
        distanceTraveled++;
    }

    for (j = 0; j < 2; j++) {
        i = self->index & 0x3F;
        if (self->distanceTraveled[i] >= 1.0f) {
            // Spherical coordinate system.
            phi = Rand_CenteredFloat(0x10000);
            theta = Rand_ZeroFloat(0x2000);
            self->initialPositions[i].x = 400.0f * Math_CosS(phi) * Math_CosS(theta);
            self->initialPositions[i].y = 400.0f * Math_SinS(theta);
            self->initialPositions[i].z = 400.0f * Math_SinS(phi) * Math_CosS(theta);
            self->distanceTraveled[i] = 0.0f;
            self->index++;
        }
    }
}

void FUN_003f2d90(Actor* thisx, PlayState* play) {
    EffDust* self = (EffDust*)thisx;

    self->actionFunc(self, play);
}

void FUN_003f2d88(Actor* thisx, PlayState* play) {
    EffDust* self = (EffDust*)thisx;

    self->drawFunc(thisx, play);
}
}
