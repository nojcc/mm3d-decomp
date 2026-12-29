/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eff_shield_particle.c.
 * EffectShieldParticle_Destroy. `this` is `self`; FUN_004518d4 is mm's Effect_GetPlayState. MM3D's: the NULL test
 * covers the whole function (0x4999D8), and after the light it gives back +0x1D8 (FUN_001b6574, 0x499A48) and
 * frees the list of draw commands at +0x1D4 (0x499A5C-0x499A74).
 * EffectShieldParticle_Init and EffectShieldParticle_Update are NON_MATCHING: see the comments on them.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include <new>
#include "z_eff_shield_particle.h"
#include "source_locations.h"

extern "C" {

void EffectShieldParticle_Destroy(void* thisx) {
    EffectShieldParticle* self = (EffectShieldParticle*)thisx;

    if (self != NULL) {
        if (self->lightDecay == true) {
            if (self->lightNode == FUN_004518d4()->lightCtx.listHead) {
                FUN_004518d4()->lightCtx.listHead = self->lightNode->next;
            }
            LightContext_RemoveLight(FUN_004518d4(), &FUN_004518d4()->lightCtx, self->lightNode);
        }
        if (self->unk_1D8 != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->unk_1D8);
            self->unk_1D8 = NULL;
        }
        if (self->unk_1D4 != NULL) {
            FUN_001c449c(self->unk_1D4);
            FUN_001c4514(self->unk_1D4);
            FUN_001dace8(D_0072F7F0, self->unk_1D4);
            self->unk_1D4 = NULL;
        }
    }
}

#ifdef NON_MATCHING
// MM3D's: the drawing list (0x499930), and the duration times 3/2, rounded (0x499854). About 17 words off: the
// registers from the copies of the three floats on (0x49983C).
void EffectShieldParticle_Init(void* thisx, void* initParamsx) {
    EffectShieldParticle* self = (EffectShieldParticle*)thisx;
    EffectShieldParticleInit* initParams = (EffectShieldParticleInit*)initParamsx;
    EffectShieldParticleElement* elem;

    if ((self != NULL) && (initParams != NULL)) {
        self->numElements = initParams->numElements;
        if (self->numElements > ARRAY_COUNT(self->elements)) {
            return;
        }

        self->position = initParams->position;
        self->primColorStart = initParams->primColorStart;
        self->envColorStart = initParams->envColorStart;
        self->primColorMid = initParams->primColorMid;
        self->envColorMid = initParams->envColorMid;
        self->primColorEnd = initParams->primColorEnd;
        self->envColorEnd = initParams->envColorEnd;
        CopyF32(&self->deceleration, &initParams->deceleration);
        CopyF32(&self->maxInitialSpeed, &initParams->maxInitialSpeed);
        CopyF32(&self->lengthCutoff, &initParams->lengthCutoff);
        self->duration = (s32)(initParams->duration * 3.0f / 2.0f + 0.5f);
        self->timer = 0;

        for (elem = &self->elements[0]; elem < &self->elements[self->numElements]; elem++) {
            elem->initialSpeed = (Rand_ZeroOne() * (self->maxInitialSpeed * 0.5f)) + (self->maxInitialSpeed * 0.5f);
            elem->endXChange = elem->initialSpeed;
            elem->endX = 0.0f;
            elem->startXChange = 0.0f;
            elem->startX = 0.0f;
            elem->yaw = Rand_ZeroOne() * 65534.0f;
            elem->pitch = Rand_ZeroOne() * 65534.0f;
        }

        self->unk_1D4 =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_shield_particle_cpp_144)) Unk79CEC0(&D_0066C350);
        FUN_001f1a94(self->unk_1D4);
        FUN_001f1e90(self->unk_1D4, 0, (u32)D_0066C34C);
        self->unk_1D8 = FUN_001fd604(FUN_001df8b8(), self->unk_1D4, 0, 1);

        self->lightDecay = initParams->lightDecay;
        if (self->lightDecay == true) {
            self->lightInfo.type = 0; // mm's LIGHT_POINT_NOGLOW
            self->lightInfo.params.point = initParams->lightPoint;
            self->lightNode = FUN_001e77c4(FUN_004518d4(), &FUN_004518d4()->lightCtx, &self->lightInfo);
        } else {
            self->lightNode = NULL;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Scaled to 30 frames a second; the speeds stop at 0 with <= where mm has < (0x4C9788). 22 words off: the registers of
// the element's floats.
s32 EffectShieldParticle_Update(void* thisx) {
    EffectShieldParticle* self = (EffectShieldParticle*)thisx;
    EffectShieldParticleElement* elem;

    if (self == NULL) {
        return 0;
    }

    for (elem = &self->elements[0]; elem < &self->elements[self->numElements]; elem++) {
        elem->endXChange -= self->deceleration * (2.0f / 3.0f);
        if (elem->endXChange <= 0.0f) {
            elem->endXChange = 0.0f;
        }

        if (elem->startXChange > 0.0f) {
            elem->startXChange -= self->deceleration * (2.0f / 3.0f);
            if (elem->startXChange <= 0.0f) {
                elem->startXChange = 0.0f;
            }
        }

        elem->endX += elem->endXChange * (2.0f / 3.0f);
        elem->startX += elem->startXChange * (2.0f / 3.0f);

        if ((elem->startXChange == 0.0f) && (self->lengthCutoff < (elem->endX - elem->startX))) {
            CopyF32(&elem->startXChange, &elem->initialSpeed);
        }
    }

    if (self->lightDecay == true) {
        self->lightInfo.params.point.radius /= 2;
    }

    self->timer++;

    if (self->timer > self->duration) {
        return 1;
    }

    return 0;
}
#endif
}
