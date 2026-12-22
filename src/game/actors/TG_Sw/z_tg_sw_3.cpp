/* armcc 5.04 b82 matched TU. */
/* FUN_002ed16c (0x2ED16C), mm's TGSw_Init. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_TG_Sw/z_tg_sw.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/TG_Sw/z_tg_sw.h"

extern "C" {

void FUN_002ed16c(Actor* thisx, PlayState* play) {
    TGSw* self = (TGSw*)thisx;

    self->actor.csId = self->actor.world.rot.z;
    self->actionFunc = TGSw_Idle;
}
}
