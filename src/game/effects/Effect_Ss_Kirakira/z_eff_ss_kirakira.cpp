/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Kirakira/z_eff_ss_kirakira.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "global.h"

#define rEnvColorA regs[9]
#define rScale regs[11]
#define rLifespan regs[12]

extern "C" {

void func_80977F28(PlayState* play, u32 index, EffectSs* self) {
    self->rScale = self->rEnvColorA * Math_SinS((32768.0f / self->rLifespan) * self->life);
}
}
