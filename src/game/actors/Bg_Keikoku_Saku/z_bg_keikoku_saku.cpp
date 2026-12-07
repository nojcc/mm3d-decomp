/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Keikoku_Saku/z_bg_keikoku_saku.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the home position added
 * before the BREG offset, the other way round from mm. */
#include "game/actors/Bg_Keikoku_Saku/z_bg_keikoku_saku.h"

extern "C" {

void BgKeikokuSaku_Update(Actor* thisx, PlayState* play) {
    BgKeikokuSaku* self = (BgKeikokuSaku*)thisx;

    if (self->timer) {
        self->timer--;
    }
    self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x + BREG(5);
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + BREG(6);
    self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + BREG(7);
    self->dyna.actor.scale.x = (BREG(10) / 1000.0f) + 0.1f;
    self->dyna.actor.scale.y = (BREG(11) / 1000.0f) + 0.1f;
    self->dyna.actor.scale.z = (BREG(12) / 1000.0f) + 0.1f;
    self->actionFunc(self, play);
}
}
