/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Minislime/z_en_minislime.c.
 * EnMinislime_BreakFromBigslime. Its own file, so the ice-shard effect and the grow setup stay
 * out of line.
 * MM3D's: the attack timer is 60. */
#include "game/actors/En_Minislime/z_en_minislime.h"

extern "C" {

void EnMinislime_AddIceShardEffect(EnMinislime* self);
void EnMinislime_SetupGrowAndShrink(EnMinislime* self);

void EnMinislime_BreakFromBigslime(EnMinislime* self, PlayState* play) {
    self->actor.shape.rot.x += self->actor.world.rot.x;
    if (self->actor.velocity.y < 0.0f) {
        self->collider.base.ocFlags1 |= OC1_ON;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            EnMinislime_AddIceShardEffect(self);
            self->attackTimer = 60;
            EnMinislime_SetupGrowAndShrink(self);
        }
    }
}
}
