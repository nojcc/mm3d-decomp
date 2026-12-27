/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Peehat/z_en_peehat.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_808982E0 is\n *
 * static (MM3D inlines it), unk_2B4 steps by unk_2B2 times 2/3 rounded (STEP_30FPS), the timers are 60 and 15 (mm's
 * 40
 * and 10), the turn on an OC hit is 0x1555 (0x2000 times 2/3) while the turn on an AT hit stays 0x2000, and\n *
 * func_800B3030 takes an extra argument (11).
 * func_80897520, with func_80897390 (static: MM3D inlines it) and func_80897648 (inlined there too, and out of
 * line at 0x30CB14, where func_80898454 calls it). MM3D's there: no writes of the
 * sphere collider's acFlags (mm sets and clears AC_ON), Link within 700 units (mm's 740), and unk_2B0 timers of 24
 * and 12 (mm's 16 and 8).
 * func_80897864: as mm's.
 * func_80897D48, with func_80897498 (static: MM3D inlines it): unk_2B4 steps by STEP_30FPS(unk_2B2) (mm adds
 * unk_2B2).
 * func_80898454, with func_808971DC and func_808984E0 (static: MM3D inlines them). MM3D's func_808984E0 sets speed
 * before unk_2B2 and unk_2B0 and clears unk_2C4 before the sphere's AC_ON (mm: unk_2B2, unk_2B0, speed; AC_ON,
 * unk_2C4); its unk_2B0 is 27 and its color filter 160 for 21 frames (mm's 14, and 255 for 14).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnPeehat_Init builds the skeleton with FUN_004e7848 (skeleton and animation indices 0) where mm calls
 * SkelAnime_Init, keeps MM3D's model from func_003B9C2C at 0x694, copies floorHeight through a core register
 * (CopyF32, 1 site), sets each hint id, sets the larva's
 * scale.x and scale.z in two statements (mm chains them) and its velocity.y after its hint id (mm: after its
 * scale). func_80897A34 is static (MM3D inlines it) and its unk_2B0 is 45 (mm's 30).
 */
#include "game/actors/En_Peehat/z_en_peehat.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_WOOD,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 50, 120, -20, { 0, 0, 0 } },
};

static ColliderSphereInit sSphereInit = {
    {
        COL_MATERIAL_HIT6,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_SPHERE,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 0, { { 0, 0, 0 }, 40 }, 100 },
};

static ColliderTrisInit sTrisInit = {
    {
        COL_MATERIAL_METAL,
        AT_NONE | AT_TYPE_ENEMY,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_TYPE_1,
        COLSHAPE_TRIS,
    },
    2,
    sEnPeehatTrisElementsInit,
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x0),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0x1),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(2, 0x2),
    /* Ice arrow      */ DMG_ENTRY(2, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x0),
    /* Zora barrier   */ DMG_ENTRY(0, 0x5),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0x0),
    /* Spin attack    */ DMG_ENTRY(1, 0x0),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0x0),
};

static CollisionCheckInfoInit2 sColChkInfoInit1 = { 15, 50, 120, -20, MASS_HEAVY };

static CollisionCheckInfoInit2 sColChkInfoInit2 = { 1, 20, 15, -5, 30 };

#ifdef NON_MATCHING
// 17 words off: the game holds play in r5 and copies it to r6 after the statics are set up (the known play-copy
// blocker), with the guards' base in r6 and self in r7 until then. MM3D passes EffectSsHahen_Spawn a display list
// index of -1 (mm's NULL).
void func_80897258(PlayState* play, EnPeehat* self, Vec3f* arg2, f32 arg3, f32 arg4) {
    static Vec3fCtor D_80899558(0.0f, 8.0f, 0.0f);
    static Vec3fCtor D_80899564(0.0f, -1.5f, 0.0f);
    Vec3f sp44;
    s16 sp42 = (s32)Rand_Next() >> 0x10;
    s32 temp_v1;

    CopyF32(&sp44.y, &self->actor.floorHeight);
    sp44.x = (Math_SinS(sp42) * arg3) + arg2->x;
    sp44.z = (Math_CosS(sp42) * arg3) + arg2->z;

    D_80899564.x = Rand_CenteredFloat(1.05f);
    D_80899564.z = Rand_CenteredFloat(1.05f);
    D_80899558.y = Rand_CenteredFloat(4.0f) + 8.0f;

    EffectSsHahen_Spawn(play, &sp44, &D_80899558, &D_80899564, 0, (Rand_ZeroFloat(5.0f) + 12.0f) * arg4,
                        HAHEN_OBJECT_DEFAULT, 10, -1);
}
#endif

static void func_808982E0(EnPeehat* self) {
    FUN_00515538(&self->skelAnime, OBJECT_PH_ANIM_000844, -4.0f);
    self->actor.speed = -9.0f;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actionFunc = func_80898338;
}

void func_80897A94(EnPeehat* self, PlayState* play) {
    s32 pad;

    if ((self->actor.parent != NULL) && (self->actor.parent->update == NULL)) {
        self->actor.parent = NULL;
    }

    if ((self->actor.world.pos.y - self->actor.floorHeight) >= 70.0f) {
        Math_StepToF(&self->actor.velocity.y, -1.3f, 0.5f);
    } else {
        Math_StepToF(&self->actor.velocity.y, -0.135f, 0.05f);
    }

    if (self->unk_2B0 > 0) {
        self->unk_2B0--;
    } else {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x33E);
        self->colliderCylinder.base.ocFlags1 |= OC1_ON;
    }

    self->actor.shape.rot.y += 0x15E;
    FUN_004cfab0(&self->skelAnime);
    Math_ScaledStepToS(&self->unk_2B2, 0xFA0, 0x1F4);
    self->unk_2B4 += STEP_30FPS(self->unk_2B2);
    Math_StepToF(&self->unk_2C4, 0.075f, 0.005f);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PIHAT_SM_FLY);

    if (self->colliderTris.base.atFlags & AT_BOUNCED) {
        self->colliderTris.base.atFlags &= ~(AT_BOUNCED | AT_ON);
        self->actor.colChkInfo.health = 0;
        func_808982E0(self);
    } else if ((self->colliderCylinder.base.acFlags & AC_HIT) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_800B3030(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, 40, 7, 0, 11);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_PIHAT_SM_DEAD);
        }
        Actor_Kill(&self->actor);
    } else if (self->colliderTris.base.atFlags & AT_HIT) {
        self->colliderTris.base.atFlags &= ~AT_HIT;
        if (BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y) > 0) {
            self->actor.world.rot.y -= 0x2000;
        } else {
            self->actor.world.rot.y += 0x2000;
        }
        self->unk_2B0 = 60;
    } else if (self->colliderCylinder.base.ocFlags1 & OC1_HIT) {
        self->colliderCylinder.base.ocFlags1 &= ~OC1_HIT;
        if ((BINANG_SUB(Actor_WorldYawTowardActor(&self->actor, self->colliderCylinder.base.oc),
                        self->actor.world.rot.y)) > 0) {
            self->actor.world.rot.y -= 0x1555;
        } else {
            self->actor.world.rot.y += 0x1555;
        }
        self->unk_2B0 = 15;
    }
}

static void func_80897390(EnPeehat* self, PlayState* play) {
    s32 i;
    s16 phi_s2 = BINANG_ROT180(self->actor.yawTowardsPlayer);
    Actor* actor;

    self->colliderCylinder.base.acFlags &= ~AC_HIT;

    for (i = 3 - self->unk_2AC; i > 0; i--) {
        actor = Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_PEEHAT, self->actor.world.pos.x,
                                   self->actor.world.pos.y + 50.0f, self->actor.world.pos.z, 0, phi_s2, 0, 1);
        phi_s2 += 0x5555;

        if (actor != NULL) {
            (self->unk_2AC)++;
        }
    }

    self->unk_2B0 = 12;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PIHAT_DAMAGE);
}

void func_80897648(EnPeehat* self) {
    if (self->actionFunc != func_80898454) {
        FUN_0046bf8c(&self->skelAnime, OBJECT_PH_ANIM_0009C4, 0.0f, 3.0f,
                     FUN_00240c0c(&self->skelAnime, OBJECT_PH_ANIM_0009C4), ANIMMODE_ONCE, 0.0f);
    }
    self->unk_2B0 = 24;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PIHAT_UP);
    self->actionFunc = func_808976DC;
}

void func_80897520(EnPeehat* self, PlayState* play) {
    if (!gCommonData.save.isNight) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        if (self->actor.xzDistToPlayer < 700.0f) {
            func_80897648(self);
        } else {
            Math_StepToF(&self->actor.shape.yOffset, -1000.0f, 10.0f);
        }
    } else {
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        Math_StepToF(&self->actor.shape.yOffset, -1000.0f, 50.0f);
        if (self->unk_2B0 != 0) {
            self->unk_2B0--;
            if (self->unk_2B0 & 4) {
                Math_StepToF(&self->unk_2C4, 0.205f, 0.235f);
            } else {
                Math_StepToF(&self->unk_2C4, 0.0f, 0.005f);
            }
        } else if (self->colliderCylinder.base.acFlags & AC_HIT) {
            func_80897390(self, play);
        }
    }
}

void func_80897864(EnPeehat* self) {
    FUN_00512ba4(&self->skelAnime, OBJECT_PH_ANIM_0005C4);
    self->unk_2B8 = 0.0f;
    if (self->actionFunc == func_80898338) {
        self->unk_2AD = -self->unk_2AD;
    } else {
        self->unk_2AD = (Rand_ZeroOne() < 0.5f) ? 1 : -1;
    }
    self->colliderTris.base.atFlags |= AT_ON;
    self->actionFunc = func_80897910;
}

static void func_80897498(EnPeehat* self) {
    FUN_0046bf8c(&self->skelAnime, OBJECT_PH_ANIM_0009C4, 0.0f, 3.0f,
                 FUN_00240c0c(&self->skelAnime, OBJECT_PH_ANIM_0009C4), ANIMMODE_ONCE, 0.0f);
    self->unk_2B0 = 0;
    self->unk_2AD = 1;
    self->colliderCylinder.base.acFlags &= ~AC_HIT;
    self->actionFunc = func_80897520;
}

static void func_80897A34(EnPeehat* self) {
    FUN_00512ba4(&self->skelAnime, OBJECT_PH_ANIM_0005C4);
    self->unk_2B0 = 45;
    self->actor.speed = 5.3f;
    self->colliderTris.base.atFlags |= AT_ON;
    self->actionFunc = func_80897A94;
}

#ifdef NON_MATCHING
// 7 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnPeehat_Init(Actor* thisx, PlayState* play) {
    EnPeehat* self = (EnPeehat*)thisx;

    Actor_ProcessInitChain(&self->actor, sEnPeehatInitChain);
    FUN_004e7848(&self->actor, play, &self->skelAnime, 0, OBJECT_PH_ANIM_0009C4, self->jointTable, self->morphTable,
                 OBJECT_PH_LIMB_MAX);
    self->model = func_003B9C2C(&self->actor, play, 1, 1);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 27.0f);
    self->unk_2B0 = 0;
    Math_Vec3f_Copy(&self->actor.focus.pos, &self->actor.world.pos);
    CopyF32(&self->actor.floorHeight, &self->actor.world.pos.y);
    Collider_InitAndSetCylinder(play, &self->colliderCylinder, &self->actor, &sCylinderInit);
    Collider_InitAndSetSphere(play, &self->colliderSphere, &self->actor, &sSphereInit);
    Collider_InitAndSetTris(play, &self->colliderTris, &self->actor, &sTrisInit, self->colliderTriElements);

    if (self->actor.params == 0) {
        CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit1);
        if (gCommonData.save.isNight) {
            self->actor.shape.yOffset = -1000.0f;
        }
        Actor_SetScale(&self->actor, 0.036f);
        self->actor.hintId = TATL_HINT_ID_PEAHAT;
        func_80897498(self);
    } else {
        CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit2);
        self->actor.scale.x = 0.006f;
        self->actor.scale.z = 0.006f;
        self->actor.scale.y = 0.003f;

        self->colliderCylinder.dim.radius = 20;
        self->colliderCylinder.dim.height = 15;
        self->colliderCylinder.dim.yShift = -5;
        self->actor.hintId = TATL_HINT_ID_PEAHAT_LARVA;
        self->actor.velocity.y = 6.0f;
        self->colliderCylinder.base.ocFlags1 &= ~OC1_ON;

        func_80897A34(self);
    }
}
#endif

void func_80897D48(EnPeehat* self, PlayState* play) {
    Vec3f sp34;

    Math_StepToF(&self->actor.shape.yOffset, -1000.0f, 50.0f);
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x32);

    if (FUN_004cfab0(&self->skelAnime)) {
        func_80897498(self);
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        Actor_PlaySfx(&self->actor, NA_SE_EN_PIHAT_LAND);
    } else if (self->actor.world.pos.y > self->actor.floorHeight) {
        Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.floorHeight, 0.3f, 3.5f, 0.25f);
        if ((self->actor.world.pos.y - self->actor.floorHeight) < 60.0f) {
            Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
            CopyF32(&sp34.y, &self->actor.floorHeight);
            func_800BBFB0(play, &sp34, 80.0f, 1, 150, 100, 1);
            func_80897258(play, self, &sp34, 75.0f, 2.0f);
        }
    }
    Math_ScaledStepToS(&self->unk_2B2, 0, 0x64);
    self->unk_2B4 += STEP_30FPS(self->unk_2B2);
}

static void func_808971DC(EnPeehat* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->colliderSphere.base.colMaterial = COL_MATERIAL_HIT6;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, PEEHAT_BODYPART_MAX, 2, 0.5f, 0.35f);
    }
}

static void func_808984E0(EnPeehat* self) {
    FUN_00515538(&self->skelAnime, OBJECT_PH_ANIM_000844, -4.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_PIHAT_DAMAGE);
    self->actor.speed = 10.0f;
    self->unk_2B2 = 0xFA0;
    self->unk_2B0 = 27;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->unk_2C4 = 0.0f;
    self->colliderSphere.base.acFlags &= ~AC_ON;
    if (self->actor.colChkInfo.health == 0) {
        self->actor.velocity.y = 6.0f;
    }
    self->actionFunc = func_80898594;
}

void func_80898454(EnPeehat* self, PlayState* play) {
    if (self->unk_2B0 != 0) {
        self->unk_2B0--;
    }

    Math_StepToF(&self->actor.world.pos.y, self->actor.floorHeight, 8.0f);

    if (self->unk_2B0 == 0) {
        func_808971DC(self, play);
        if (self->actor.colChkInfo.health == 0) {
            func_808984E0(self);
        } else {
            func_80897648(self);
        }
    }
}
}
