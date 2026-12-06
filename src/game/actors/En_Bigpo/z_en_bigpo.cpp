/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's idleTimer of 23 where mm's is 15. EnBigpo_SetupFireRevealed is static here because MM3D
 * inlines it. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

void EnBigpo_ScoopSoulFadingAway(EnBigpo* self, PlayState* play) {
    EnBigpo_AdjustPoAlpha(self, -13);
    if (self->mainColor.a == 0) { // fully invisible
        Actor_Kill(&self->actor);
    }
}

static void EnBigpo_SetupFireRevealed(EnBigpo* self) {
    self->actor.draw = EnBigpo_RevealedFire;
    self->idleTimer = 23;
    self->actionFunc = EnBigpo_RevealedFireGrowing;
}

void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play) {
    if (self->actor.params == BIG_POE_TYPE_REVEALED_FIRE) {
        EnBigpo_SetupFireRevealed(self);
    }
}
}
