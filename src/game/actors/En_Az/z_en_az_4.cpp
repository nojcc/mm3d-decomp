/* armcc 5.04 b82 matched TU. */
/* FUN_00415040 (0x415040), mm's func_80A97C24. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

void FUN_00415040(EnAz* self, PlayState* play) {
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    self->actionFunc = func_80A97C4C;
}
}
