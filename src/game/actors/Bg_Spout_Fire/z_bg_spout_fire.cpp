/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Spout_Fire/z_bg_spout_fire.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the fire rises and
 * sinks by moving actor.world.pos.y, to 0 by 37.5 and to -80 by 15, where mm grows and shrinks actor.scale.y (to 0.1
 * by 0.025 and to 0.01 by 0.01), and the rise only steps while world.pos.y is not 0. func_80A60C24 is static: MM3D
 * inlines it. func_80A60C94: the timer starts at 8, where mm's is 5. */
#include "game/actors/Bg_Spout_Fire/z_bg_spout_fire.h"

extern "C" {

static s32 func_80A60C24(BgSpoutFire* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f sp18;

    Actor_WorldToActorCoords(&self->actor, &sp18, &player->actor.world.pos);
    if ((fabsf(sp18.x) < 100.0f) && (fabsf(sp18.z) < 120.0f)) {
        return true;
    } else {
        return false;
    }
}

void func_80A60D10(BgSpoutFire* self, PlayState* play) {
    if (func_80A60C24(self, play)) {
        if (self->actor.world.pos.y != 0.0f) {
            Math_StepToF(&self->actor.world.pos.y, 0.0f, 37.5f);
        }
    } else if (Math_StepToF(&self->actor.world.pos.y, -80.0f, 15.0f)) {
        self->actor.draw = NULL;
        self->actionFunc = func_80A60C94;
    } else {
        self->timer = 0;
    }
}

void func_80A60C94(BgSpoutFire* self, PlayState* play) {
    if (func_80A60C24(self, play)) {
        self->actor.draw = BgSpoutFire_Draw;
        self->timer = 8;
        self->actionFunc = func_80A60CDC;
    }
}

// 0x4B4BA8: draws the model with a copy of the actor's matrix, where mm draws display lists.
void BgSpoutFire_Draw(Actor* thisx, PlayState* play) {
    BgSpoutFire* self = (BgSpoutFire*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
