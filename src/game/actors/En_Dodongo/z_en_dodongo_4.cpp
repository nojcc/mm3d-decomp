/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c.
 * func_808773C4, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * The idle animation is index 0. The timer is FUN_001f7488, the frame-scaled Rand_S16Offset. */
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void func_808773C4(EnDodongo* self) {
    Animation_MorphToLoop(&self->skelAnime, object_dodongo_Anim_004C20, -4.0f);
    self->actor.speed = 0.0f;
    self->timer = FUN_001f7488(30, 50);
    self->actionFunc = func_80877424;
}
}
