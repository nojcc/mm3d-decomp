/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * EnCrow_SetupFlyIdle's out-of-line copy (z_en_crow.cpp keeps a static one, which EnCrow_Respawn inlines). Body as
 * mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: timer is 150 (mm's 100), and
 * playSpeed is set through FUN_004f7144, which the link replaces with its one store, second, where mm sets it last
 * (the game keeps self in r4 across that call). */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

void EnCrow_SetupFlyIdle(EnCrow* self) {
    self->timer = 150;
    FUN_004f7144(&self->skelAnime, 1.0f);
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = EnCrow_FlyIdle;
}
}
