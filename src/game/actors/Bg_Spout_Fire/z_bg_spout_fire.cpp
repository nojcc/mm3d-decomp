/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Spout_Fire/z_bg_spout_fire.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the fire rises and
 * sinks by moving actor.world.pos.y, to 0 by 37.5 and to -80 by 15, where mm grows and shrinks actor.scale.y (to 0.1
 * by 0.025 and to 0.01 by 0.01), and the rise only steps while world.pos.y is not 0. func_80A60C24 is static: MM3D
 * inlines it. func_80A60C94: the timer starts at 8, where mm's is 5.
 * BgSpoutFire_Init, the init slot of the actor's profile (0x65E38C, actor 0x10B): the scale is 0.1 on every axis (mm's
 * 0.135, 0.01, 0.135), mm's flame textures are gone, the actor is a DynaPolyActor with a mesh (FUN_00334434(actor,
 * play, 0)) and a model (func_003B9C2C(actor, play, 2, 1)), and it starts 80 down. sBgSpoutFireColChkInfoInit and
 * sBgSpoutFireCylinderInit are placed at their addresses (symbols/data.csv).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Spout_Fire/z_bg_spout_fire.h"

extern "C" {

void BgSpoutFire_Init(Actor* thisx, PlayState* play) {
    BgSpoutFire* self = (BgSpoutFire*)thisx;

    self->dyna.actor.scale.x = self->dyna.actor.scale.z = self->dyna.actor.scale.y = 0.1f;
    self->flameTexIndex = 0;
    Collider_InitAndSetCylinder(play, &self->collider, &self->dyna.actor, &sBgSpoutFireCylinderInit);
    CopyF32(&self->collider.dim.pos.y, &self->dyna.actor.world.pos.y);
    CollisionCheck_SetInfo(&self->dyna.actor.colChkInfo, NULL, &sBgSpoutFireColChkInfoInit);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    self->model = func_003B9C2C(&self->dyna.actor, play, 2, 1);
    self->dyna.actor.world.pos.y = -80.0f;
    self->actionFunc = func_80A60C94;
}

static s32 func_80A60C24(BgSpoutFire* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f sp18;

    Actor_WorldToActorCoords(&self->dyna.actor, &sp18, &player->actor.world.pos);
    if ((fabsf(sp18.x) < 100.0f) && (fabsf(sp18.z) < 120.0f)) {
        return true;
    } else {
        return false;
    }
}

void func_80A60D10(BgSpoutFire* self, PlayState* play) {
    if (func_80A60C24(self, play)) {
        if (self->dyna.actor.world.pos.y != 0.0f) {
            Math_StepToF(&self->dyna.actor.world.pos.y, 0.0f, 37.5f);
        }
    } else if (Math_StepToF(&self->dyna.actor.world.pos.y, -80.0f, 15.0f)) {
        self->dyna.actor.draw = NULL;
        self->actionFunc = func_80A60C94;
    } else {
        self->timer = 0;
    }
}

void func_80A60C94(BgSpoutFire* self, PlayState* play) {
    if (func_80A60C24(self, play)) {
        self->dyna.actor.draw = BgSpoutFire_Draw;
        self->timer = 8;
        self->actionFunc = func_80A60CDC;
    }
}

// 0x4B4BA8: draws the model with a copy of the actor's matrix, where mm draws display lists.
void BgSpoutFire_Draw(Actor* thisx, PlayState* play) {
    BgSpoutFire* self = (BgSpoutFire*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
