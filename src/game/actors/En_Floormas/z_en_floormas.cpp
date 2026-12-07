/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame is FUN_004cfac0 with its 2/3 step, and skelAnime.curFrame
 * is read through FUN_004ab850. func_808D2A20 and func_808D2AB8 are static: MM3D inlines them. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

static void func_808D2AB8(EnFloormas* self) {
    self->collider.base.atFlags &= ~(AT_HIT | AT_ON);
    self->collider.base.acFlags &= ~(AC_HIT | AC_ON);
    self->collider.base.ocFlags1 &= ~(OC1_HIT | OC1_ON);
    self->actionFunc = func_808D2AF4;
}

static void func_808D2A20(EnFloormas* self) {
    EnFloormas* parent = (EnFloormas*)self->actor.parent;
    EnFloormas* child = (EnFloormas*)self->actor.child;

    self->drawDmgEffAlpha = 0.0f;

    if ((parent->actionFunc == func_808D2AA8) && (child->actionFunc == func_808D2AA8)) {
        func_808D2AB8(parent);
        func_808D2AB8(child);
        Actor_Kill(&self->actor);
    } else {
        self->actor.draw = NULL;
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_UPDATE_CULLING_DISABLED);
        self->actionFunc = func_808D2AA8;
    }
}

void func_808D24F0(EnFloormas* self, PlayState* play) {
    Actor* phi_s1;

    FUN_004cfab0(&self->skelAnime);
    if (self->actor.parent->params == ENFLOORMAS_GET_7FFF_40) {
        phi_s1 = self->actor.parent;
    } else if (self->actor.child->params == ENFLOORMAS_GET_7FFF_40) {
        phi_s1 = self->actor.child;
    } else {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
            self->actor.params = ENFLOORMAS_GET_7FFF_10;
            func_808D1740(self);
        }
        return;
    }

    if (FUN_004cfac0(&self->skelAnime, 20.0f, 2.0f / 3)) {
        self->actor.speed = 5.0f;
        self->actor.velocity.y = 7.0f;
    } else if (FUN_004ab850(&self->skelAnime) < 20.0f) {
        Math_ApproachS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, phi_s1), 2, 0xE38);
    } else if (((phi_s1->world.pos.y - self->actor.world.pos.y) < -10.0f) &&
               (fabsf(self->actor.world.pos.x - phi_s1->world.pos.x) < 10.0f) &&
               (fabsf(self->actor.world.pos.z - phi_s1->world.pos.z) < 10.0f)) {
        func_808D2A20(self);
        self->collider.base.ocFlags1 |= OC1_ON;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_LAND);
        func_808D1740(self);
    }

    if ((fabsf(self->actor.world.pos.x - phi_s1->world.pos.x) < 5.0f) &&
        (fabsf(self->actor.world.pos.z - phi_s1->world.pos.z) < 5.0f)) {
        Math_StepToF(&self->actor.speed, 0.0f, 2.0f);
    }
}
}
