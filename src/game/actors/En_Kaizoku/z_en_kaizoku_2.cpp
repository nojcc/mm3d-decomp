/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_SetupCircle in its own unit: z_en_kaizoku.cpp calls it out of line. No playSpeed store. combatTimer is
 * the 20 fps count (Rand_ZeroOne() * 30 + 30) times 3/2, rounded. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_SetupCircle(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SIDESTEP);
    self->actor.speed = Rand_CenteredFloat(12.0f);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->combatTimer = (s16)(0.5f + (Rand_ZeroOne() * 30.0f + 30.0f) * 3.0f * 0.5f);
    self->circlingRate = 0.0f;
    self->action = KAIZOKU_ACTION_CIRCLE;
    self->actionFunc = EnKaizoku_Circle;
}
}
