/* armcc 5.04 b82 matched TU. */
/* EnDs2n_Idle (0x529D24). From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ds2n/z_en_ds2n.c.
 * EnDs2n_Idle, as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's skeleton has 34
 * limbs. */
#include "game/actors/En_Ds2n/z_en_ds2n.h"

extern "C" {

void EnDs2n_Idle(EnDs2n* self, PlayState* play) {
    SubS_UpdateFidgetTables(play, self->fidgetTableY, self->fidgetTableZ, ARRAY_COUNT(self->fidgetTableY));
}
}
