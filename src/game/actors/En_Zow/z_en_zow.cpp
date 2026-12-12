/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zow/z_en_zow.c.
 * func_80BDD79C. `this` is `self`. The counter test is `> 5`, mm's `>= 6`, and the water line is
 * pos.y + depth + -180. */
#include "game/actors/En_Zow/z_en_zow.h"

extern "C" {

void func_80BDD79C(EnZow* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 400.0f) {
        self->actor.velocity.y = 4.0f;
        self->actionFunc = func_80BDD6BC;
    }

    if (self->unk_2CE > 5) {
        self->unk_2CE -= 5;
    } else {
        self->unk_2CE = 0;
    }

    if (self->actor.depthInWater > 180.0f) {
        self->actor.world.pos.y = self->actor.world.pos.y + self->actor.depthInWater + -180.0f;
    }
}
}
