/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombf/z_en_bombf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnBombf_SetupAction is
 * static: MM3D inlines it. EnBombf's layout is MM3D's (the Actor is 0x1F8 bytes; Init keeps three models from
 * func_003B9C2C after unk_204). */
#include "game/actors/En_Bombf/z_en_bombf.h"

extern "C" {

static void EnBombf_SetupAction(EnBombf* self, EnBombfActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_808AEF68(EnBombf* self, PlayState* play) {
    if (Actor_HasNoParent(&self->actor, play)) {
        EnBombf_SetupAction(self, func_808AEE3C);
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        func_808AEE3C(self, play);
    } else {
        self->actor.velocity.y = 0.0f;
    }
}
}
