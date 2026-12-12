/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_M_Thunder/z_en_m_thunder.c.
 * EnMThunder_UnkType_Attack. `this` is `self`. func_808B5EEC is inlined. The charging countdown runs while
 * timer is under 3 (mm tests under 2). The scroll adds alphaFrac times 2/3. The light lerp's 0.1 is
 * scaled by 2/3 and written ungrouped, so 2, 1/3 and 0.1 stay separate factors. scaleTarget is a byte
 * promoted to float. */
#include "game/actors/En_M_Thunder/z_en_m_thunder.h"

extern "C" {

#ifdef NON_MATCHING
// 13 off, same size. The scroll product stays in s2 and s3; the game keeps it in s4 and s5, and that lets
// it load 2.0 and 1/3 ahead of the compare.

static void func_808B5EEC(EnMThunder* self, PlayState* play) {
    if (self->timer < 3) {
        if (self->chargingAlpha < 40) {
            self->chargingAlpha = 0;
        } else {
            self->chargingAlpha -= 40;
        }
    }

    self->scroll += self->alphaFrac * (2.0f / 3.0f);

    if (self->adjustLightsArg1 < self->lightColorFrac) {
        self->adjustLightsArg1 += (self->lightColorFrac - self->adjustLightsArg1) * 2.0f / 3.0f * 0.1f;
    } else {
        self->adjustLightsArg1 = self->lightColorFrac;
    }
}

void EnMThunder_UnkType_Attack(EnMThunder* self, PlayState* play) {
    if (Math_StepToF(&self->lightColorFrac, 0.0f, 0.0625f)) {
        Actor_Kill(&self->actor);
    } else {
        Math_SmoothStepToF(&self->actor.scale.x, self->scaleTarget, 0.6f, 0.8f, 0.0f);
        Actor_SetScale(&self->actor, self->actor.scale.x);
    }

    if (self->lightColorFrac > (6.0f / 10.0f)) {
        self->alphaFrac = 1.0f;
    } else {
        self->alphaFrac = self->lightColorFrac * (10.0f / 6.0f);
    }

    func_808B5EEC(self, play);
}
#endif
}
