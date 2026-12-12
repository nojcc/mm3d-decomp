/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Boss01_Bug_Dead. `this` is `self`. Off the ground the spin is 0x1555 and 0xAAB (mm's 0x2000 and 0x1000).
 * sOdolwaBugCount is PlayState's, at 0xEFFE. */
#include "game/actors/Boss_01/z_boss_01.h"

extern "C" {

void Boss01_Bug_Dead(Boss01* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
        Math_ApproachZeroF(&self->actor.speed, 1.0f, 2.0f);
        Math_ApproachZeroF(&self->actor.scale.y, 1.0f, 0.00075f);
        Math_ApproachF(&self->bugDrawDmgEffScale, 1.0f, 0.5f, 0.15f);

        if (self->actor.scale.y < 0.001f) {
            Math_ApproachZeroF(&self->bugDrawDmgEffAlpha, 1.0f, 0.05f);
            if (self->bugDrawDmgEffAlpha < 0.01f) {
                Actor_Kill(&self->actor);
                Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, 0x60);
                play->sOdolwaBugCount--;
            }
        }

        Math_ApproachS(&self->actor.shape.rot.x, 0, 1, 0x800);
    } else {
        self->actor.shape.rot.x -= 0x1555;
        self->actor.shape.rot.z += 0xAAB;
    }
}
}
