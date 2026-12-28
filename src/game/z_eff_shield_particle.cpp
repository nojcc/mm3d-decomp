/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eff_shield_particle.c.
 * EffectShieldParticle_Destroy. `this` is `self`; FUN_004518d4 is mm's Effect_GetPlayState. MM3D's: the NULL test
 * covers the whole function (0x4999D8), and after the light it gives back +0x1D8 (FUN_001b6574, 0x499A48) and
 * frees the list of draw commands at +0x1D4 (0x499A5C-0x499A74). */
#include "z_eff_shield_particle.h"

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
}
