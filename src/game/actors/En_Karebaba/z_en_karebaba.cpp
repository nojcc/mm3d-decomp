/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKarebaba_ResetColliders and EnKarebaba_SetupDead are static: MM3D
 * inlines them into EnKarebaba_DeadItemDrop. EnKarebaba_SetupDead's 300 is mm's 200 scaled for 30 frames a second, and
 * EnKarebaba_Regrow grows over 30 frames, mm's 20.
 * EnKarebaba_Retract turns shape.rot.y by 0x10000 / 15 a frame (mm's 0x10000 / 10, scaled for 30 frames a second).
 * EnKarebaba_Update declares self before mm's play2 alias (mm has both orders), passes NA_SE_EV_ICE_FREEZE where
 * mm passes NA_SE_EV_ICE_FREEZE - SFX_FLAG and calls FUN_002130a4 (mm's CollisionCheck_SetOC).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * The file's data is as the game's: the skeleton and animation handles (gDekuBabaSkel, gDekuBabaFastChompAnim, indices
 * 0), then mm's statics at MM3D's values (the cylinders' dimensions are floats). EnKarebaba_Init makes the object's
 * five models with FUN_001f4fec and the skeleton with FUN_004e7848 where mm calls SkelAnime_Init, and sets bit 3 of
 * the actor's unk_020[0]; EnKarebaba_Destroy frees the skeleton (FUN_001fd148) and the models (FUN_004d196c).
 * EnKarebaba_SetupGrow, EnKarebaba_SetupAwaken, EnKarebaba_SetupSpin, EnKarebaba_SetupDying,
 * EnKarebaba_SetupShrinkDie, EnKarebaba_SetupDeadItemDrop, EnKarebaba_SetupRetract, EnKarebaba_SetupRegrow,
 * EnKarebaba_SpawnIceEffects and EnKarebaba_SetDamageEffects are static: MM3D inlines them. MM3D's 30 frames a second:
 * EnKarebaba_Grow grows over 30 frames (mm's 20), EnKarebaba_Awaken turns by 0x10000 / 15 (mm's / 10), the upright
 * timer is 60 (mm's 40), the spin 60 (mm's 40) with its angle from STEP_30FPS(timer) and a 0x1D5 turn step (mm's
 * 0x2C0), and the frozen timers are 5 (mm's 3). EnKarebaba_SetDamageEffects also sets a colour filter
 * (Actor_SetColorFilter(0x400000, 160, 0, 21)), and Actor_Spawn and EffectSsHahen_SpawnBurst take MM3D's last
 * arguments. EnKarebaba_SetupGrow sets world.pos.y before the timer (mm: after), EnKarebaba_SetupUpright sets the two
 * colliders' heights in one chained assignment (mm sets each on its own line), and EnKarebaba_Init reads params and
 * hintId as the Actor's s16 fields.
 */
#include "game/actors/En_Karebaba/z_en_karebaba.h"

extern "C" {

static void* gDekuBabaSkel = (void*)0;
static struct AnimationHeader* gDekuBabaFastChompAnim = (struct AnimationHeader*)0;

static ColliderCylinderInit sHurtCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 7, 25, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sAttackCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_ON | AT_TYPE_ENEMY,
        AC_NONE,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_WOOD,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 4, 25, 0, { 0, 0, 0 } },
};

static CollisionCheckInfoInit sColChkInfoInit = { 1, 15, 80, MASS_HEAVY };

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x0),
    /* Deku Stick     */ DMG_ENTRY(3, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(1, 0x0),
    /* Goron punch    */ DMG_ENTRY(2, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, KAREBABA_DMGEFF_FIRE),
    /* Ice arrow      */ DMG_ENTRY(2, KAREBABA_DMGEFF_ICE),
    /* Light arrow    */ DMG_ENTRY(2, KAREBABA_DMGEFF_LIGHT),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x0),
    /* Zora barrier   */ DMG_ENTRY(1, KAREBABA_DMGEFF_ELECTRIC),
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

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(lockOnArrowOffset, 2500, ICHAIN_CONTINUE),
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_1, ICHAIN_STOP),
};

static void EnKarebaba_SetupGrow(EnKarebaba* self) {
    Actor_SetScale(&self->actor, 0.0f);
    self->actor.shape.rot.x = -0x4000;
    self->actor.world.pos.y = self->actor.home.pos.y + 14.0f;
    self->timer = 0;
    self->actionFunc = EnKarebaba_Grow;
}

void EnKarebaba_SetupIdle(EnKarebaba* self) {
    Actor_SetScale(&self->actor, 0.005f);
    self->actor.shape.rot.x = -0x4000;
    self->actor.world.pos.y = self->actor.home.pos.y + 14.0f;
    self->actionFunc = EnKarebaba_Idle;
}

#ifdef NON_MATCHING
// About 12 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnKarebaba_Init(Actor* thisx, PlayState* play) {
    EnKarebaba* self = (EnKarebaba*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 22.0f);
    FUN_001f4fec(&self->actor, play, &self->stemTopModel, 1, &self->stemMiddleModel, 2, &self->stemBaseModel, 3,
                 &self->baseLeavesModel, 4, &self->stickDropModel, 5, NULL);
    FUN_004e7848(&self->actor, play, &self->skelAnime, gDekuBabaSkel, gDekuBabaFastChompAnim, self->jointTable,
                 self->morphTable, DEKUBABA_LIMB_MAX);
    self->actor.unk_020[0] |= 8;

    Collider_InitAndSetCylinder(play, &self->hurtCollider, &self->actor, &sHurtCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->hurtCollider);
    Collider_InitAndSetCylinder(play, &self->attackCollider, &self->actor, &sAttackCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->attackCollider);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);

    self->boundFloor = NULL;
    if (self->actor.params == KAREBABA_MINI) {
        self->actor.hintId = TATL_HINT_ID_MINI_BABA;
    } else {
        self->actor.hintId = TATL_HINT_ID_WILTED_DEKU_BABA;
    }

    if (self->actor.params == ENKAREBABA_0) {
        EnKarebaba_SetupGrow(self);
    } else {
        EnKarebaba_SetupIdle(self);
    }
}
#endif

void EnKarebaba_Destroy(Actor* thisx, PlayState* play) {
    EnKarebaba* self = (EnKarebaba*)thisx;

    Collider_DestroyCylinder(play, &self->hurtCollider);
    Collider_DestroyCylinder(play, &self->attackCollider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(&self->actor, &self->stemTopModel, &self->stemMiddleModel, &self->stemBaseModel,
                 &self->baseLeavesModel, &self->stickDropModel, NULL);
}

static void EnKarebaba_SpawnIceEffects(EnKarebaba* self, PlayState* play) {
    s32 bodyPartsCount;

    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;

        if (self->actor.params == KAREBABA_MINI) {
            bodyPartsCount = 1;
        } else {
            bodyPartsCount = KAREBABA_BODYPART_MAX;
        }
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, bodyPartsCount, 4, 0.3f, 0.2f);
    }
}

static void EnKarebaba_SetDamageEffects(EnKarebaba* self, PlayState* play) {
    if (self->actor.colChkInfo.damageEffect == KAREBABA_DMGEFF_FIRE) {
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 3.0f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    } else if (self->actor.colChkInfo.damageEffect == KAREBABA_DMGEFF_LIGHT) {
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 3.0f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_LIGHT_ORBS;

        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->hurtCollider.elem.acDmgInfo.hitPos.x,
                    self->hurtCollider.elem.acDmgInfo.hitPos.y, self->hurtCollider.elem.acDmgInfo.hitPos.z, 0, 0, 0,
                    CLEAR_TAG_PARAMS(CLEAR_TAG_SMALL_LIGHT_RAYS), 1);
    } else if (self->actor.colChkInfo.damageEffect == KAREBABA_DMGEFF_ICE) {
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 1.0f;
        self->drawDmgEffFrozenSteamScale = 1.125f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
    } else if (self->actor.colChkInfo.damageEffect == KAREBABA_DMGEFF_ELECTRIC) {
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 3.0f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_MEDIUM;
    }
    Actor_SetColorFilter(&self->actor, 0x400000, 160, 0, 21);
}

static void EnKarebaba_ResetColliders(EnKarebaba* self) {
    self->hurtCollider.dim.radius = 7;
    self->hurtCollider.dim.height = 25;
    self->hurtCollider.base.colMaterial = COL_MATERIAL_HARD;
    self->hurtCollider.base.acFlags |= AC_HARD;
    self->attackCollider.dim.height = 25;
}

void EnKarebaba_Grow(EnKarebaba* self, PlayState* play) {
    f32 scale;

    self->timer++;
    scale = self->timer * (1.0f / 30.0f);
    Actor_SetScale(&self->actor, 0.005f * scale);
    self->actor.world.pos.y = self->actor.home.pos.y + (14.0f * scale);
    if (self->timer == 30) {
        EnKarebaba_SetupIdle(self);
    }
}

static void EnKarebaba_SetupAwaken(EnKarebaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaFastChompAnim, 4.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, gDekuBabaFastChompAnim), ANIMMODE_LOOP, -3.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_WAKEUP);
    self->actionFunc = EnKarebaba_Awaken;
}

void EnKarebaba_Idle(EnKarebaba* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 200.0f) && (fabsf(self->actor.playerHeightRel) < 30.0f)) {
        EnKarebaba_SetupAwaken(self);
    }
}

void EnKarebaba_SetupUpright(EnKarebaba* self) {
    if (self->actionFunc != EnKarebaba_Spin) {
        Actor_SetScale(&self->actor, 0.01f);

        self->hurtCollider.base.colMaterial = COL_MATERIAL_HIT6;
        self->hurtCollider.base.acFlags &= ~AC_HARD;
        self->hurtCollider.dim.radius = 15;

        if (self->actor.params == ENKAREBABA_1) {
            self->attackCollider.dim.height = self->hurtCollider.dim.height = 80;
        } else {
            self->attackCollider.dim.height = self->hurtCollider.dim.height = 35;
        }
    }

    self->timer = 60;
    self->actionFunc = EnKarebaba_Upright;
}

void EnKarebaba_Awaken(EnKarebaba* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f) && (self->actor.params == KAREBABA_MINI)) {
        EnKarebaba_SetupUpright(self);
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.z);

    if ((self->actor.params == ENKAREBABA_1) &&
        Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y + 60.0f, 5.0f)) {
        EnKarebaba_SetupUpright(self);
    }

    self->actor.shape.rot.y += 0x10000 / 15;
    EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, 3.0f, 0, 12, 5, 1, HAHEN_OBJECT_DEFAULT, 10, -1);
}

static void EnKarebaba_SetupDying(EnKarebaba* self) {
    if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer = 0;
        self->actor.gravity = -0.8f;
        self->actor.velocity.y = 4.0f;
        self->actor.world.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
        self->actor.speed = 3.0f;
    } else {
        self->timer = 5;
    }

    Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_JR_DEAD);
    self->actor.flags |= (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED);
    self->actionFunc = EnKarebaba_Dying;
}

static void EnKarebaba_SetupShrinkDie(EnKarebaba* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_DEKU_JR_DEAD);
    self->actor.flags |= (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer = 5;
    }
    self->actionFunc = EnKarebaba_ShrinkDie;
}

static void EnKarebaba_SetupRetract(EnKarebaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaFastChompAnim, -3.0f,
                 FUN_00240c08(&self->skelAnime, gDekuBabaFastChompAnim), 0.0f, ANIMMODE_ONCE, -3.0f);
    EnKarebaba_ResetColliders(self);
    self->actionFunc = EnKarebaba_Retract;
}

static void EnKarebaba_SetupSpin(EnKarebaba* self) {
    self->timer = 60;
    self->actionFunc = EnKarebaba_Spin;
}

void EnKarebaba_Upright(EnKarebaba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_MIZUBABA1_MOUTH);
    }

    if (self->hurtCollider.base.acFlags & AC_HIT) {
        EnKarebaba_SetDamageEffects(self, play);
        if (self->actor.params == ENKAREBABA_1) {
            EnKarebaba_SetupDying(self);
        } else {
            EnKarebaba_SetupShrinkDie(self);
        }
        Enemy_StartFinishingBlow(play, &self->actor);
    } else if (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->actor.world.pos) > 240.0f) {
        EnKarebaba_SetupRetract(self);
    } else if ((self->timer == 0) && (self->actor.params == ENKAREBABA_1)) {
        EnKarebaba_SetupSpin(self);
    }
}

#ifdef NON_MATCHING
// 3 words off: the game holds 2.0f in s1 and 1/3 in s2 for STEP_30FPS(timer); armcc swaps the two registers.
void EnKarebaba_Spin(EnKarebaba* self, PlayState* play) {
    s32 temp; // Used for cylinder radius and shape rotations
    f32 headDistHorizontal;

    if (self->timer != 0) {
        self->timer--;
    }

    FUN_004cfab0(&self->skelAnime);

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_MIZUBABA1_MOUTH);
    }

    temp = STEP_30FPS(self->timer);
    temp = 20 - temp;
    temp = 20 - ABS_ALT(temp);
    if (temp > 10) {
        temp = 10;
    }

    self->attackCollider.dim.radius = (s16)(sAttackCylinderInit.dim.radius + (temp * 2));
    self->actor.shape.rot.x = 0xC000 - temp * 0x100;
    self->actor.shape.rot.y += temp * 0x1D5;
    self->actor.world.pos.y = (Math_SinS(self->actor.shape.rot.x) * -60.0f) + self->actor.home.pos.y;

    headDistHorizontal = Math_CosS(self->actor.shape.rot.x) * 60.0f;
    self->actor.world.pos.x = (headDistHorizontal * Math_SinS(self->actor.shape.rot.y)) + self->actor.home.pos.x;
    self->actor.world.pos.z = (headDistHorizontal * Math_CosS(self->actor.shape.rot.y)) + self->actor.home.pos.z;

    if (self->hurtCollider.base.acFlags & AC_HIT) {
        EnKarebaba_SetDamageEffects(self, play);
        EnKarebaba_SetupDying(self);
        Enemy_StartFinishingBlow(play, &self->actor);
    } else if (self->timer == 0) {
        EnKarebaba_SetupUpright(self);
    }
}
#endif

static void EnKarebaba_SetupDeadItemDrop(EnKarebaba* self, PlayState* play) {
    Actor_SetScale(&self->actor, 0.03f);
    self->actor.shape.yOffset = 1000.0f;
    self->actor.shape.shadowScale = 3.0f;
    self->actor.shape.rot.x -= 0x4000;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_MISC);
    self->timer = 300;
    self->actor.flags &= ~ACTOR_FLAG_DRAW_CULLING_DISABLED;
    self->drawDmgEffAlpha = 0.0f;
    self->actionFunc = EnKarebaba_DeadItemDrop;
}

#ifdef NON_MATCHING
// The scratch registers for the dust loop's counts and the float zero differ.
void EnKarebaba_Dying(EnKarebaba* self, PlayState* play) {
    s32 i;
    Vec3f dustPos;
    f32 xIncr;
    f32 yIncr;
    f32 zIncr;

    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer--;
        if (self->timer == 0) {
            self->actor.gravity = -0.8f;
            self->actor.speed = 3.0f;
            self->actor.velocity.y = 4.0f;
            self->actor.world.rot.y = self->actor.shape.rot.y + 0x8000;
            EnKarebaba_SpawnIceEffects(self, play);
        }
    } else {
        Math_StepToF(&self->actor.speed, 0.0f, 0.1f);

        if (self->timer == 0) {
            Math_ScaledStepToS(&self->actor.shape.rot.x, 0x4800, 0x71C);
            EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 3.0f, 0, 12, 5, 1, HAHEN_OBJECT_DEFAULT, 10, -1);

            if ((self->actor.scale.x > 0.005f) && ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) ||
                                                   (self->actor.bgCheckFlags & BGCHECKFLAG_WALL))) {
                self->actor.scale.z = 0.0f;
                self->actor.scale.y = 0.0f;
                self->actor.scale.x = 0.0f;
                self->actor.speed = 0.0f;
                self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
                EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 3.0f, 0, 12, 5, 15, HAHEN_OBJECT_DEFAULT, 10,
                                         -1);
            }

            if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
                self->timer = 1;
            }
        } else if (self->timer == 1) {
            Math_Vec3f_Copy(&dustPos, &self->actor.world.pos);

            yIncr = Math_SinS(self->actor.shape.rot.x) * 20.0f;
            xIncr = -20.0f * Math_CosS(self->actor.shape.rot.x) * Math_SinS(self->actor.shape.rot.y);
            zIncr = -20.0f * Math_CosS(self->actor.shape.rot.x) * Math_CosS(self->actor.shape.rot.y);

            for (i = 0; i < 4; i++) {
                func_800B1210(play, &dustPos, &gZeroVec3f, &gZeroVec3f, 500, 50);
                dustPos.x += xIncr;
                dustPos.y += yIncr;
                dustPos.z += zIncr;
            }

            func_800B1210(play, &self->actor.home.pos, &gZeroVec3f, &gZeroVec3f, 500, 100);
            EnKarebaba_SetupDeadItemDrop(self, play);
        }
    }
}
#endif

static void EnKarebaba_SetupDead(EnKarebaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaFastChompAnim, 0.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f);
    EnKarebaba_ResetColliders(self);
    self->actor.shape.rot.x = -0x4000;
    self->timer = 300;
    self->actor.parent = NULL;
    self->actor.shape.shadowScale = 0.0f;
    self->drawDmgEffAlpha = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actionFunc = EnKarebaba_Dead;
}

void EnKarebaba_ShrinkDie(EnKarebaba* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer--;
        if (self->timer == 0) {
            EnKarebaba_SpawnIceEffects(self, play);
        }
    } else {
        if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.0005f)) {
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_DEKU_NUTS_1);
            EnKarebaba_SetupDead(self);
        } else {
            EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 3.0f, 0, 12, 5, 1, HAHEN_OBJECT_DEFAULT, 10, -1);
            Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 1.0f);
        }

        CopyF32(&self->actor.scale.y, &self->actor.scale.x);
        CopyF32(&self->actor.scale.z, &self->actor.scale.y);
    }
}

void EnKarebaba_DeadItemDrop(EnKarebaba* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (Actor_HasParent(&self->actor, play) || (self->timer == 0)) {
        EnKarebaba_SetupDead(self);
    } else {
        Actor_OfferGetItemNearby(&self->actor, play, GI_DEKU_STICKS_1);
    }
}

void EnKarebaba_Retract(EnKarebaba* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Math_StepToF(&self->actor.scale.x, 0.005f, 0.0005f) && (self->actor.params == KAREBABA_MINI)) {
        EnKarebaba_SetupIdle(self);
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.z);

    if ((self->actor.params == ENKAREBABA_1) &&
        Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y + 14.0f, 5.0f)) {
        EnKarebaba_SetupIdle(self);
    }

    self->actor.shape.rot.y += 0x10000 / 15;
    EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, 3.0f, 0, 12, 5, 1, HAHEN_OBJECT_DEFAULT, 10, -1);
}

void EnKarebaba_Regrow(EnKarebaba* self, PlayState* play) {
    f32 scale;

    self->timer++;
    scale = self->timer * (1.0f / 30.0f);
    Actor_SetScale(&self->actor, 0.005f * scale);
    self->actor.world.pos.y = self->actor.home.pos.y + (14.0f * scale);

    if (self->timer == 30) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        if (self->actor.params == ENKAREBABA_1) {
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_ENEMY);
        }
        EnKarebaba_SetupIdle(self);
    }
}

static void EnKarebaba_SetupRegrow(EnKarebaba* self) {
    self->actor.shape.yOffset = 0.0f;
    self->actor.shape.shadowScale = 22.0f;
    CopyF32(&self->attackCollider.dim.radius, &sAttackCylinderInit.dim.radius);
    Actor_SetScale(&self->actor, 0.0f);
    self->actionFunc = EnKarebaba_Regrow;
}

#ifdef NON_MATCHING
// 4 words off: the game reads sAttackCylinderInit.dim.radius through the object's own address in the pool; armcc
// reaches it from the file's data base (+0x70).
void EnKarebaba_Dead(EnKarebaba* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        EnKarebaba_SetupRegrow(self);
    }
}
#endif

void EnKarebaba_Update(Actor* thisx, PlayState* play2) {
    EnKarebaba* self = (EnKarebaba*)thisx;
    PlayState* play = play2;
    f32 max;

    self->actionFunc(self, play);

    if (self->drawDmgEffAlpha > 0.0f) {
        if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            Math_StepToF(&self->drawDmgEffAlpha, 0.0f, 0.05f);
            self->drawDmgEffScale = (self->drawDmgEffAlpha + 1.0f) * 0.375f;
            self->drawDmgEffScale = CLAMP_MAX(self->drawDmgEffScale, 0.75f);
        } else if (!Math_StepToF(&self->drawDmgEffFrozenSteamScale, 0.75f, 0.75f / 40)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_FREEZE);
        }
    }

    if (self->actionFunc != EnKarebaba_Dead) {
        if (self->actionFunc == EnKarebaba_Dying) {
            Actor_MoveWithGravity(&self->actor);
            Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 15.0f, 10.0f,
                                    UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
        } else {
            Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
            if (self->boundFloor == NULL) {
                self->boundFloor = self->actor.floorPoly;
            }
        }

        if ((self->actionFunc != EnKarebaba_Dying) && (self->actionFunc != EnKarebaba_ShrinkDie) &&
            (self->actionFunc != EnKarebaba_DeadItemDrop)) {
            if ((self->actionFunc != EnKarebaba_Regrow) && (self->actionFunc != EnKarebaba_Grow)) {
                CollisionCheck_SetAT(play, &play->colChkCtx, &self->attackCollider.base);
                CollisionCheck_SetAC(play, &play->colChkCtx, &self->hurtCollider.base);
            }

            FUN_002130a4(play, &play->colChkCtx, &self->attackCollider.base);
            Actor_SetFocus(&self->actor, (self->actor.scale.x * 10.0f) / 0.01f);

            max = self->actor.home.pos.y + 40.0f;
            CopyF32(&self->actor.focus.pos.x, &self->actor.home.pos.x);
            self->actor.focus.pos.y = CLAMP_MAX(self->actor.focus.pos.y, max);
            CopyF32(&self->actor.focus.pos.z, &self->actor.home.pos.z);
        }
    }
}
}
