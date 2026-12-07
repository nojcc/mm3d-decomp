/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_809C53A4 is static because
 * MM3D inlines it. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

static void func_809C53A4(EnBomBowlMan* self) {
    self->actor.draw = EnBomBowlMan_Draw;
    self->actor.world.pos.x = 1360.0f;
    self->actor.world.pos.z = -1870.0f;
    EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_RUN, 1.0f);
    self->unk_29C = 3;
    self->actionFunc = func_809C5408;
}

void func_809C5310(EnBomBowlMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->actor.world.pos.x < 1510.0f) {
        if (player->transformation != PLAYER_FORM_DEKU) {
            if (self->actor.xzDistToPlayer < self->unk_2C8) {
                Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
                func_809C53A4(self);
            }
        } else {
            Actor_Kill(&self->actor);
        }
    }
}
}
