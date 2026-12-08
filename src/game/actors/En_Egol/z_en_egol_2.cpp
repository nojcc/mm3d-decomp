/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c: EnEgol_SetupStop,
 * which EnEgol_Retreat (z_en_egol.cpp) calls out of line, where armcc would inline it in one unit. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: it changes no animation when the action is
 * EnEgol_Retreat, and plays its animation 16 when the current one is EYEGORE_ANIM_WALK (mm picks EYEGORE_ANIM_LASER or
 * EYEGORE_ANIM_STUN_END by isRetreating alone, as MM3D does for the other animations). */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

void EnEgol_SetupStop(EnEgol* self) {
    if (self->actionFunc != EnEgol_Retreat) {
        if (self->animIndex != EYEGORE_ANIM_WALK) {
            if (!self->isRetreating) {
                EnEgol_ChangeAnim(self, EYEGORE_ANIM_LASER);
            } else {
                EnEgol_ChangeAnim(self, EYEGORE_ANIM_STUN_END);
            }
        } else {
            EnEgol_ChangeAnim(self, EYEGORE_ANIM_16);
        }
    }
    self->action = EYEGORE_ACTION_STOP;
    self->actionFunc = EnEgol_Stop;
}
}
