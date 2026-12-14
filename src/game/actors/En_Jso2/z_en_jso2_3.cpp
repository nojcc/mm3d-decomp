/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c.
 * EnJso2_SetupCirclePlayer, in its own unit so the matched functions in z_en_jso2.cpp are left alone.
 * `this` is `self`. The circling step is 0x258 * 2 / 3 (mm's 0x258). */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

void EnJso2_SetupCirclePlayer(EnJso2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_BOUNCE);
    self->circlingAngle = player->actor.shape.rot.y;
    self->circlingAngularVelocity = 0x258 * 2 / 3;
    self->action = EN_JSO2_ACTION_CIRCLE_PLAYER;
    self->isTeleporting = false;
    self->bodyCollider.base.acFlags |= AC_HARD;
    self->actionFunc = EnJso2_CirclePlayer;
}
}
