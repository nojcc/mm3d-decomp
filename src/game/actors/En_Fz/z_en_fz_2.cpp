/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fz/z_en_fz.c: EnFz_Melt, which calls
 * EnFz_SetupDie (z_en_fz.cpp) out of line, where armcc would inline it in one unit. Body as mm's but for `this`,
 * which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Fz/z_en_fz.h"

extern "C" {

void EnFz_Melt(EnFz* self, PlayState* play) {
    Math_StepToF(&self->actor.scale.y, 0.0006f, 0.0006f);

    if (self->actor.scale.y < 0.006f) {
        self->actor.scale.x += 0.001f;
        self->actor.scale.z += 0.001f;
    }

    if (self->actor.scale.y < 0.004f) {
        self->envAlpha -= 20;
        if (self->envAlpha > 255) {
            self->envAlpha = 0;
        }
    }

    if (self->envAlpha == 0) {
        EnFz_SetupDie(self, play);
    }
}
}
