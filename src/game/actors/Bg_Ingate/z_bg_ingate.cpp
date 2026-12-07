/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ingate/z_bg_ingate.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, DynaPolyActor_IsPlayerOnTop as
 * FUN_004ec7dc, and a check MM3D adds that the player has health left before the boat's text. */
#include "game/actors/Bg_Ingate/z_bg_ingate.h"

extern "C" {

void func_809541B8(BgIngate* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->unk160 & 0x4) {
        if ((player->transformation == PLAYER_FORM_HUMAN) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
            (self->dyna.actor.xzDistToPlayer < 40.0f)) {
            if ((self->dyna.actor.playerHeightRel > 15.0f) && (gCommonData.save.health != 0)) {
                Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
                self->dyna.actor.textId = 0x9E6;
                Message_StartTextbox(play, self->dyna.actor.textId, NULL);
                self->actionFunc = func_809543D4;
            }
        }
    } else if (!FUN_004ec7dc(&self->dyna)) {
        self->unk160 |= 4;
    }
}
}
