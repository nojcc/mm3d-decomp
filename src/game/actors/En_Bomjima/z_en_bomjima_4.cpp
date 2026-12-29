/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80C00234. Its own unit: z_en_bomjima.cpp defines func_80BFE65C static and inlines it into matched
 * functions. `this` is `self`. The collider radius and height are the floats 15 and 40. */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void func_80C00234(EnBomjima* self) {
    EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
    self->collider.dim.radius = 15.0f;
    self->collider.dim.height = 40.0f;
    func_80BFE65C(self);
    self->actionFunc = func_80C00284;
}
}
