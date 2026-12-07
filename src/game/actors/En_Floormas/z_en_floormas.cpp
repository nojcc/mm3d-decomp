/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame is FUN_004cfac0 with its 2/3 step, and skelAnime.curFrame
 * is read through FUN_004ab850. func_808D2A20 and func_808D2AB8 are static: MM3D inlines them, as it does
 * func_808D217C and func_808D08D0. MM3D's func_808D2040 sets speed before unk_18E, which is 75 (mm 50; unk_190 in
 * func_808D08D0 is 60, mm 40: 20 to 30 frames a second), passes grabPlayer a third argument, 0, and then calls
 * FUN_004d06c0; func_808D217C's animation is an index through FUN_0046bf8c (Animation_Change), and it clears
 * speed and velocity.y before the attention flag. D_808D3900 is this file's data, placed at its address
 * (symbols/data.csv). */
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

static Vec3f D_808D3900[] = {
    { 25.0f, 45.0f, -7.0f },  // PLAYER_FORM_FIERCE_DEITY
    { 25.0f, 40.0f, -12.0f }, // PLAYER_FORM_GORON
    { 25.0f, 35.0f, -2.0f },  // PLAYER_FORM_ZORA
    { 10.0f, 20.0f, -4.0f },  // PLAYER_FORM_DEKU
    { 15.0f, 25.0f, -2.0f },  // PLAYER_FORM_HUMAN
};

static void func_808D08D0(EnFloormas* self) {
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->collider.base.acFlags |= AC_HARD;
    self->collider.elem.acDmgInfo.dmgFlags &= ~0x8000;
    self->unk_190 = 60;
}

static void func_808D217C(EnFloormas* self, Player* player) {
    Vec3f* ptr;

    FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_JUMP, 1.0f, 36.0f, 45.0f, ANIMMODE_ONCE, -3.0f);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    func_808D08D0(self);
    ptr = &D_808D3900[GET_PLAYER_FORM];
    self->actor.home.pos.x = ptr->z * Math_SinS(self->actor.shape.rot.y);
    self->actor.home.pos.y = CLAMP(-self->actor.playerHeightRel, ptr->x, ptr->y);
    self->actor.home.pos.z = ptr->z * Math_CosS(self->actor.shape.rot.y);
    FUN_001ee1dc(&player->actor.world.pos, &self->actor.home.pos, &self->actor.world.pos);
    self->actor.shape.rot.x = -0x4CE0;
    self->actionFunc = func_808D22C8;
}

void func_808D2040(EnFloormas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004ab850(&self->skelAnime) < 20.0f) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
    } else if (FUN_004cfac0(&self->skelAnime, 20.0f, 2.0f / 3)) {
        self->actor.speed = 5.0f;
        self->actor.velocity.y = 7.0f;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
        self->unk_18E = 75;
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_LAND);
        func_808D1740(self);
    } else if ((self->actor.playerHeightRel < -10.0f) && (self->collider.base.ocFlags1 & OC1_HIT) &&
               (&player->actor == self->collider.base.oc)) {
        play->grabPlayer(play, player, 0);
        FUN_004d06c0(play);
        func_808D217C(self, player);
    }
}
}
