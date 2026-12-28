/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls:
 * SkelAnime_Update is FUN_004cfab0, Animation_OnFrame is FUN_004cfac0 with its 2/3 step, and skelAnime.unk_3C.curFrame
 * is read through FUN_004ab850. func_808D2A20 and func_808D2AB8 are static: MM3D inlines them, as it does
 * func_808D217C and func_808D08D0. MM3D's func_808D2040 sets speed before unk_18E, which is 75 (mm 50; unk_190 in
 * func_808D08D0 is 60, mm 40: 20 to 30 frames a second), passes grabPlayer a third argument, 0, and then calls
 * FUN_004d06c0; func_808D217C's animation is an index through FUN_0046bf8c (Animation_Change), and it clears
 * speed and velocity.y before the attention flag. D_808D3900 is this file's data, placed at its address
 * (symbols/data.csv).
 * func_808D1458 inlines func_808D161C, func_808D1B44 func_808D0C14, func_808D0F80 func_808D1380 (and through it
 * func_808D08D0), func_808D0B50 func_808D1380 and func_808D0C14, func_808D1D6C func_808D1FD4 and func_808D2484, and
 * func_808D1F7C func_808D2A20; all static. MM3D's: func_808D161C sets unk_18E to 38 (mm 25) and func_808D1B44 sets
 * unk_194 to 75 (mm 50), 20 to 30 frames a second; func_808D1458 turns rot.x by 213 (mm 0x140) and raises world.pos.y
 * by 10 * 2 / 3 a frame (mm 10); animations are indices: func_808D0C14's through FUN_00515538
 * (Animation_MorphToPlayOnce), func_808D1380's, func_808D1FD4's and func_808D2484's through FUN_0046bf8c
 * (Animation_Change), with FUN_00240c0c for Animation_GetLastFrame. CopyF32 copies a float where the game's bytes copy
 * it through a core register (CONTRIBUTING section 6).
 * func_808D2AF4 is mm's body. FUN_004256c4 is mm's EnFloormas_Destroy, the destroy slot of the profile at 0x675C70
 * (number 0x3B); MM3D also frees the skeleton (FUN_001fd148, 0x4256E8). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

void FUN_004256c4(Actor* thisx, PlayState* play) {
    EnFloormas* self = (EnFloormas*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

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

void func_808D2AF4(EnFloormas* self, PlayState* play) {
    Actor_Kill(&self->actor);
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

static void func_808D161C(EnFloormas* self) {
    self->unk_18E = 38;
    self->actor.gravity = -0.15f;
    self->actor.speed = 0.5f;
    self->actionFunc = func_808D1650;
}

void func_808D1458(EnFloormas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        func_808D161C(self);
    }

    self->actor.shape.rot.x += 213;
    self->actor.world.pos.y += 10.0f * 2 / 3;
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0xAAA);
    Math_StepToS(&self->unk_192, 1200, 100);
}

static void func_808D0C14(EnFloormas* self) {
    FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_STAND_UP, -3.0f);
    self->actionFunc = func_808D0C58;
}

void func_808D1B44(EnFloormas* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (FUN_004cfab0(&self->skelAnime)) {
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->unk_194 = 75;
            func_808D0C14(self);
        }
        Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    }
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_LAND);
    }
}

static void func_808D1380(EnFloormas* self, PlayState* play) {
    FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_HOVER, 3.0f, 0.0f, FUN_00240c0c(&self->skelAnime, FLOORMAS_ANIM_HOVER),
                 ANIMMODE_ONCE, -3.0f);
    self->actor.speed = 0.0f;
    self->actor.gravity = 0.0f;
    func_808D08D0(self);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 15.0f, 6, 20.0f, 300, 100, true);
    Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_ATTACK);
    self->actionFunc = func_808D1458;
}

void func_808D0F80(EnFloormas* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) ||
        FUN_004cfac0(&self->skelAnime, 24.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 36.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_WALK);
    }

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x71C);
    if ((self->actor.xzDistToPlayer < 280.0f) && Actor_IsFacingPlayer(&self->actor, 0x2000) &&
        !(self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        func_808D1380(self, play);
    } else if (self->actor.xzDistToPlayer > 400.0f) {
        func_808D0CE4(self);
    }
}

void func_808D0B50(EnFloormas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if ((self->actor.xzDistToPlayer < 400.0f) && !Actor_IsFacingPlayer(&self->actor, 0x4000)) {
            self->unk_190 = self->actor.yawTowardsPlayer;
            func_808D108C(self);
        } else if ((self->actor.xzDistToPlayer < 280.0f) && Actor_IsFacingPlayer(&self->actor, 0x2000)) {
            func_808D1380(self, play);
        } else {
            func_808D0C14(self);
        }
    }
}

static void func_808D1FD4(EnFloormas* self) {
    FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_JUMP, 2.0f, 0.0f, 41.0f, ANIMMODE_ONCE, 0.0f);
    self->actor.speed = 0.0f;
    self->actionFunc = func_808D2040;
}

static void func_808D2484(EnFloormas* self) {
    FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_JUMP, 2.0f, 0.0f, 41.0f, ANIMMODE_ONCE, 0.0f);
    self->actor.speed = 0.0f;
    self->actionFunc = func_808D24F0;
}

void func_808D1D6C(EnFloormas* self, PlayState* play) {
    Actor* sp2C;
    s32 flags;

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_WALK);
    }

    flags = self->actor.bgCheckFlags & BGCHECKFLAG_WALL;
    if (flags) {
        self->unk_190 = self->actor.wallYaw;
        func_808D108C(self);
    } else if (self->actor.params == ENFLOORMAS_GET_7FFF_20) {
        if (self->actor.parent->params == ENFLOORMAS_GET_7FFF_40) {
            sp2C = self->actor.parent;
        } else if (self->actor.child->params == ENFLOORMAS_GET_7FFF_40) {
            sp2C = self->actor.child;
        } else {
            self->actor.params = ENFLOORMAS_GET_7FFF_10;
            return;
        }

        Math_ScaledStepToS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, sp2C), 0x38E);

        if (Actor_WorldDistXZToActor(&self->actor, sp2C) < 80.0f) {
            func_808D2484(self);
        }
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x71C);
        if (self->actor.xzDistToPlayer < 80.0f) {
            func_808D1FD4(self);
        }
    }
}

void func_808D1F7C(EnFloormas* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.0015f)) {
        func_808D2A20(self);
    }
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
}
}
