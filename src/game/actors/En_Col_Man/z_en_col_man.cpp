/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Col_Man/z_en_col_man.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Col_Man/z_en_col_man.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

void func_80AFE25C(EnColMan* self, PlayState* play) {
    self->scale = BREG(55) * 0.01f + 0.05f;

    if (BREG(60) || (self->actor.world.rot.z != 0)) {
        if (self->actor.params == EN_COL_MAN_CUTSCENE_BOMB) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->actor.parent->world.pos.x,
                        self->actor.parent->world.pos.y, self->actor.parent->world.pos.z, 0, 0, 0,
                        CLEAR_TAG_PARAMS(CLEAR_TAG_SMALL_EXPLOSION), 1);
        } else {
            EnBom* bomb = (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x,
                                              self->actor.world.pos.y, self->actor.world.pos.z,
                                              BOMB_EXPLOSIVE_TYPE_BOMB, 0, 0, BOMB_TYPE_BODY, 1);

            if (bomb != NULL) {
                bomb->timer = 0;
            }
        }

        Actor_PlaySfx(&self->actor, NA_SE_IT_BOMB_EXPLOSION);
        Actor_Kill(&self->actor);
    }
}
}
