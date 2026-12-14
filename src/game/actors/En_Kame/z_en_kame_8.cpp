/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * EnKame_SetupIdle, in its own unit so the matched functions that call it stay calls. `this` is `self`.
 * The idle animation is index 12, morphing in over 5 frames. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_SetupIdle(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_IDLE, -5.0f);
    self->actor.speed = 0.0f;
    self->actionFunc = EnKame_Idle;
}
}
