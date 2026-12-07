/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Ghaka/z_obj_ghaka.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80B3C39C's yaw test,
 * the same range with the bounds 0x5555 and the strict compares (mm's <= -0x5556 and >= 0x5556 compile to two signed
 * compares where MM3D has one unsigned one); func_80B3C39C inlines func_80B3C29C and func_80B3C2B0, static here. */
#include "game/actors/Obj_Ghaka/z_obj_ghaka.h"

extern "C" {

static void func_80B3C29C(ObjGhaka* self) {
    self->actionFunc = func_80B3C4E0;
}

static void func_80B3C2B0(ObjGhaka* self) {
    self->actionFunc = func_80B3C624;
}

void func_80B3C39C(ObjGhaka* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yaw = self->dyna.actor.yawTowardsPlayer - self->dyna.actor.shape.rot.y;

    if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
        func_80B3C29C(self);
    } else if ((self->dyna.actor.xzDistToPlayer < 100.0f) || self->dyna.actor.isLockedOn) {
        if ((yaw < -0x5555) || (yaw > 0x5555)) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->dyna.actor, play);
            if (player->transformation == PLAYER_FORM_GORON) {
                self->dyna.actor.textId = 0xCF3;
            } else {
                self->dyna.actor.textId = 0xCF2;
            }
        }
    }

    if ((self->dyna.pushForce < 0.0f) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20) &&
        (player->transformation == PLAYER_FORM_GORON)) {
        func_80B3C2B0(self);
    } else {
        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;
    }
}
}
