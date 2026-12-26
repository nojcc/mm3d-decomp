/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's differences from mm:
 * - EnNeoReeba_Init kills the actor if FUN_0046bfd8 says so, builds the skeleton from the object's archive
 *   (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_0046bf14, animation 0) where mm calls SkelAnime_Init,
 *   sets bit 3 of the actor's unk_020[0], sets deathTimer to -1, and inlines EnNeoReeba_SetupWaitUnderground.
 *   FUN_0045c230 also frees the skeleton (FUN_001fd148).
 * - EnNeoReeba_SetupSink, EnNeoReeba_SetupRise, EnNeoReeba_SetupMove, EnNeoReeba_SetupReturnHome,
 *   EnNeoReeba_SetupDamageAnim and EnNeoReeba_SetupDeathEffects are static: MM3D inlines them. MM3D's
 *   EnNeoReeba_SetupChooseAction is FUN_00480414, out of line (its code is EnWallmas_SetupReturnToCeiling's shape).
 * - EnNeoReeba_WaitUnderground clears unk_5C4 first, does not play NA_SE_EN_STALKID_APPEAR in
 *   EnNeoReeba_SetupRise, and keeps actionTimer from going below -1.
 * - 30 frames a second: EnNeoReeba_SetupMove's speed is 2 / 3 of mm's (9.333333f for 14.0f), sfxTimer 15 (mm 10)
 *   and actionTimer 90 (mm 60); EnNeoReeba_Move's sfxTimer is 15; EnNeoReeba_SetupReturnHome's speed is 4.0f
 *   (mm 6.0f).
 * - EnNeoReeba_SetupDeathEffects plays animation 1 (FUN_0050f550) last; EnNeoReeba_SetupDamageAnim plays it
 *   after setting playSpeed, and pushes back at -8.0f
 *   (mm -12.0f, 2 / 3 of it for 30 frames a second); its and
 *   EnNeoReeba_SetupDeathEffects's colour filter is 160 for 21 frames (mm 255 for 25).
 * - EnNeoReeba_PlayDeathEffects's statics (sDeadDbVel, sDeadDbAccel) and EnNeoReeba_SpawnIce's sIceAccel are built
 *   on first use (Vec3fCtor; mm's are constant data); its drawEffectScale targets are folded (1.2f or 1.8f, 1.6f
 *   or 2.4f); once the scale is under 0.01f it spawns the dust and the drop once (deathTimer -1), sets scale.x to 0,
 *   plays NA_SE_EN_EXTINCT and waits 30 frames (deathTimer) before Actor_Kill. func_800B3030 takes MM3D's last
 *   argument (11).
 * - EnNeoReeba_SpawnIce calls Rand_Centered through FUN_001e8770.
 * EnNeoReeba_Init inlines EnNeoReeba_SetupWaitUnderground, which MM3D sets yOffset in before actionTimer;
 * EnNeoReeba_Sink, which calls it out of line, is in z_en_neo_reeba_2.cpp.
 * EnNeoReeba_Update, EnNeoReeba_Draw, EnNeoReeba_HandleHit and the effect draws are not here: MM3D's draw through
 * its own model calls.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Neo_Reeba/z_en_neo_reeba.h"

extern "C" {

typedef enum {
    /* 0x0 */ EN_NEO_REEBA_DMGEFF_IMMUNE, // No effect on the leever
    /* 0x1 */ EN_NEO_REEBA_DMGEFF_STUN,   // Turns blue, frozen in place
    /* 0x2 */ EN_NEO_REEBA_DMGEFF_FIRE,
    /* 0x3 */ EN_NEO_REEBA_DMGEFF_FREEZE, // Ice effects, frozen in place
    /* 0x4 */ EN_NEO_REEBA_DMGEFF_LIGHT,
    /* 0xC */ EN_NEO_REEBA_DMGEFF_HOOKSHOT = 0xC, // No damage, used only for hookshot
    /* 0xD */ EN_NEO_REEBA_DMGEFF_ELECTRIC_STUN,  // Electric effects, frozen in place
    /* 0xE */ EN_NEO_REEBA_DMGEFF_NONE,           // Normal hit
    /* 0xF */ EN_NEO_REEBA_DMGEFF_SHATTER         // Normal hit that can break ice if leever is frozen
} EnNeoReebaDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Deku Stick     */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Explosives     */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Zora boomerang */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Hookshot       */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_HOOKSHOT),
    /* Goron punch    */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Sword          */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Goron pound    */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Fire arrow     */ DMG_ENTRY(2, EN_NEO_REEBA_DMGEFF_FIRE),
    /* Ice arrow      */ DMG_ENTRY(2, EN_NEO_REEBA_DMGEFF_FREEZE),
    /* Light arrow    */ DMG_ENTRY(2, EN_NEO_REEBA_DMGEFF_LIGHT),
    /* Goron spikes   */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Deku spin      */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_STUN),
    /* Deku bubble    */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Zora barrier   */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_ELECTRIC_STUN),
    /* Normal shield  */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Light ray      */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Thrown object  */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Zora punch     */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Spin attack    */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
    /* Sword beam     */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Normal Roll    */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Unblockable    */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, EN_NEO_REEBA_DMGEFF_IMMUNE),
    /* Powder Keg     */ DMG_ENTRY(1, EN_NEO_REEBA_DMGEFF_SHATTER),
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT5,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x08, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 18, 30, 0, { 0, 0, 0 } },
};

#ifdef NON_MATCHING
void EnNeoReeba_Init(Actor* thisx, PlayState* play) {
    EnNeoReeba* self = (EnNeoReeba*)thisx;
    ZARInfo* zarInfo;

    if (FUN_0046bfd8(play)) {
        Actor_Kill(&self->actor);
        return;
    }

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 0.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)0, self->jointTable, self->morphTable, LEEVER_LIMB_MAX);
    thisx->unk_020[0] |= 8;

    if (!EN_NEO_REEBA_IS_LARGE(&self->actor)) {
        Actor_SetScale(&self->actor, 0.04f);
        self->actor.colChkInfo.mass = 90;
        self->actor.colChkInfo.health = 1;
    } else {
        Actor_SetScale(&self->actor, 0.05f);
        self->actor.colChkInfo.mass = 180;
        self->actor.colChkInfo.health = 3;
    }

    self->actor.colChkInfo.damageTable = &sDamageTable;
    self->actor.attentionRangeType = ATTENTION_RANGE_2;
    self->actor.hintId = TATL_HINT_ID_LEEVER;
    self->actor.gravity = -0.5f;

    CopyF32(&self->targetPos.x, &gZeroVec3f.x);
    CopyF32(&self->targetPos.y, &gZeroVec3f.y);
    CopyF32(&self->targetPos.z, &gZeroVec3f.z);
    CopyF32(&self->velToTarget.x, &gZeroVec3f.x);
    CopyF32(&self->velToTarget.y, &gZeroVec3f.y);
    CopyF32(&self->velToTarget.z, &gZeroVec3f.z);

    self->rotationAngle = 0;
    self->sfxTimer = 0;
    self->stunTimer = 0;
    self->actionTimer = 0;
    self->sinkRiseRate = 0.0f;
    self->rotationSpeed = 0.0f;
    self->deathTimer = -1;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);

    EnNeoReeba_SetupWaitUnderground(self);
}
#endif

void FUN_0045c230(Actor* thisx, PlayState* play) {
    EnNeoReeba* self = (EnNeoReeba*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void EnNeoReeba_SetupWaitUnderground(EnNeoReeba* self) {
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.draw = NULL;
    self->actor.shape.yOffset = -2000.0f;
    self->actionTimer = 10;
    self->actionFunc = EnNeoReeba_WaitUnderground;
}

static void EnNeoReeba_SetupRise(EnNeoReeba* self) {
    self->actor.draw = EnNeoReeba_Draw;
    self->sinkRiseRate = 300.0f;
    self->skelAnime.unk_3C.playSpeed = 2.0f;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnNeoReeba_RiseOutOfGround;
}

#ifdef NON_MATCHING
// Scheduling: the game loads the inlined EnNeoReeba_SetupRise's float constants in another order and uses r0
// where armcc uses r1 for a base.
void EnNeoReeba_WaitUnderground(EnNeoReeba* self, PlayState* play) {
    s32 pad;
    Player* player;

    self->unk_5C4 = 0;
    player = GET_PLAYER(play);

    if ((FUN_00503b04(&player->actor, &self->actor.home.pos) < 200.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
        (fabsf(self->actor.playerHeightRel) < 100.0f)) {
        EnNeoReeba_SetupRise(self);
    }

    if (self->actionTimer == 0) {
        CopyF32(&self->actor.world.pos.x, &self->actor.home.pos.x);
        CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
        CopyF32(&self->actor.world.pos.z, &self->actor.home.pos.z);
        self->actionTimer = -1;
    } else {
        self->actionTimer--;
        if (self->actionTimer < -1) {
            self->actionTimer = -1;
        }
    }
}
#endif

static void EnNeoReeba_SetupSink(EnNeoReeba* self) {
    self->sinkRiseRate = 0.0f;
    self->skelAnime.unk_3C.playSpeed = 2.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
    self->actionFunc = EnNeoReeba_Sink;
}

static void EnNeoReeba_SetupMove(EnNeoReeba* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIVA_MOVE);
    self->sfxTimer = 15;
    self->actionTimer = 90;
    self->actionFunc = EnNeoReeba_Move;
    self->skelAnime.unk_3C.playSpeed = 2.0f;
    self->actor.speed = 9.333333f;
}

static void EnNeoReeba_SetupReturnHome(EnNeoReeba* self) {
    self->actionFunc = EnNeoReeba_ReturnHome;
    self->actor.speed = 4.0f;
}

#ifdef NON_MATCHING
void EnNeoReeba_ChooseAction(EnNeoReeba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distToPlayer = FUN_00503b04(&player->actor, &self->actor.home.pos);

    if ((distToPlayer > 200.0f) || (fabsf(self->actor.playerHeightRel) > 100.0f)) {
        EnNeoReeba_SetupSink(self);
    } else if (self->actionTimer == 0) {
        if ((distToPlayer < 140.0f) && (fabsf(self->actor.playerHeightRel) < 100.0f)) {
            CopyF32(&self->targetPos.x, &player->actor.world.pos.x);
            CopyF32(&self->targetPos.y, &player->actor.world.pos.y);
            CopyF32(&self->targetPos.z, &player->actor.world.pos.z);
            self->targetPos.x += 10.0f * player->actor.speed * Math_SinS(player->actor.world.rot.y);
            self->targetPos.z += 10.0f * player->actor.speed * Math_CosS(player->actor.world.rot.y);
            EnNeoReeba_SetupMove(self);
        } else {
            EnNeoReeba_SetupReturnHome(self);
        }
    }

    if (self->actionTimer != 0) {
        self->actionTimer--;
    }
}
#endif

void EnNeoReeba_Move(EnNeoReeba* self, PlayState* play) {
    f32 remainingDist = Math_Vec3f_StepToXZ(&self->actor.world.pos, &self->targetPos, self->actor.speed);

    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 4.0f, 0xFA,
                             10, true);

    if (remainingDist < 2.0f) {
        FUN_00480414(self);
    } else if ((remainingDist < 40.0f) && (self->actor.speed > 3.0f)) {
        self->actor.speed -= 2.0f;
    }

    if (self->sfxTimer == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIVA_MOVE);
        self->sfxTimer = 15;
    } else {
        self->sfxTimer--;
    }

    if (self->actionTimer == 0) {
        FUN_00480414(self);
    } else {
        self->actionTimer--;
    }
}

#ifdef NON_MATCHING
// 4 words off: the game loads 2.0f into s0 after storing sinkRiseRate; this loads it into s1 beforehand.
void EnNeoReeba_ReturnHome(EnNeoReeba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 pad;
    f32 remainingDist = Math_Vec3f_StepToXZ(&self->actor.world.pos, &self->actor.home.pos, self->actor.speed);

    if (remainingDist < 2.0f) {
        FUN_00480414(self);
    } else if ((remainingDist < 40.0f) && (self->actor.speed > 3.0f)) {
        self->actor.speed -= 1.0f;
    }

    if ((FUN_00503b04(&player->actor, &self->actor.home.pos) > 200.0f) ||
        (fabsf(self->actor.playerHeightRel) > 100.0f)) {
        EnNeoReeba_SetupSink(self);
    }
}
#endif

static void EnNeoReeba_SetupDamageAnim(EnNeoReeba* self) {
    self->actionTimer = 10;
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)1);
    self->velToTarget.x = Math_SinS(self->actor.yawTowardsPlayer) * -8.0f;
    self->velToTarget.z = Math_CosS(self->actor.yawTowardsPlayer) * -8.0f;
    self->rotationSpeed = 4551.0f;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIVA_DAMAGE);
    self->actionFunc = EnNeoReeba_DamageAnim;
}

static void EnNeoReeba_SetupDeathEffects(EnNeoReeba* self) {
    self->actionTimer = 10;

    self->velToTarget.x = Math_SinS(self->actor.yawTowardsPlayer) * -12.0f;
    self->velToTarget.z = Math_CosS(self->actor.yawTowardsPlayer) * -12.0f;

    self->rotationSpeed = 3640.0f;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;

    Actor_PlaySfx(&self->actor, NA_SE_EN_RIVA_DEAD);
    self->actionFunc = EnNeoReeba_PlayDeathEffects;
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)1);
}

#ifdef NON_MATCHING
void EnNeoReeba_Frozen(EnNeoReeba* self, PlayState* play) {
    if (self->stunTimer == 0) {
        self->stunTimer = 0;
        self->drawEffectScale = 0.0f;
        self->drawEffectAlpha = 0.0f;

        if (self->actor.colChkInfo.health != 0) {
            EnNeoReeba_SetupDamageAnim(self);
        } else {
            EnNeoReeba_SetupDeathEffects(self);
        }
    } else if (self->stunTimer == 1) {
        self->stunTimer--;
        EnNeoReeba_SpawnIce(self, play);
    } else {
        self->stunTimer--;
    }
}
#endif

static f32 sDamageAnimXZScales[] = {
    0.04f, 0.04f, 0.039f, 0.042f, 0.045f, 0.043f, 0.04f, 0.035f, 0.03f, 0.033f, 0.04f
};
static f32 sDamageAnimYScales[] = { 0.04f, 0.04f, 0.041f, 0.038f, 0.035f, 0.037f, 0.04f, 0.045f, 0.05f, 0.047f, 0.04f };

void EnNeoReeba_DamageAnim(EnNeoReeba* self, PlayState* play) {
    if (self->actionTimer == 0) {
        self->rotationSpeed = 0.0f;
        FUN_00480414(self);
    } else {
        self->rotationAngle -= 0x1F40;
        Math_SmoothStepToF(&self->rotationSpeed, 0.0f, 0.5f, 182.0f, 18.0f);
        self->actor.scale.x = self->actor.scale.z = sDamageAnimXZScales[self->actionTimer];
        self->actor.scale.y = sDamageAnimYScales[self->actionTimer];

        if (EN_NEO_REEBA_IS_LARGE(&self->actor)) {
            self->actor.scale.x *= 1.5f;
            self->actor.scale.y *= 1.5f;
            self->actor.scale.z *= 1.5f;
        }

        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 4.0f,
                                 250, 10, true);
        self->actionTimer--;
    }
}

void EnNeoReeba_PlayDeathEffects(EnNeoReeba* self, PlayState* play) {
    static Vec3fCtor sDeadDbVel(0.0f, 0.0f, 0.0f);
    static Vec3fCtor sDeadDbAccel(0.0f, 4.0f, 0.0f);

    if (self->actionTimer == 0) {
        Math_ApproachZeroF(&self->actor.scale.x, 0.1f, 0.01f);
        Math_ApproachZeroF(&self->actor.scale.y, 0.1f, 0.01f);
        Math_ApproachZeroF(&self->actor.scale.z, 0.1f, 0.01f);
        Math_ApproachZeroF(&self->drawEffectAlpha, 0.1f, 0.1f);
        Math_ApproachZeroF(&self->drawEffectScale, 0.1f, 0.1f);

        if ((self->actor.scale.x < 0.01f) && (self->deathTimer == -1)) {
            func_800B3030(play, &self->actor.world.pos, &sDeadDbAccel, &sDeadDbVel, 120, 0, 0, 11);
            Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
            self->actor.scale.x = 0.0f;
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EN_EXTINCT);
            self->deathTimer = 30;
        }
        if (self->deathTimer > 0) {
            self->deathTimer--;
            if (self->deathTimer == 0) {
                Actor_Kill(&self->actor);
            }
        }
    } else {
        if (self->actionTimer <= 10) {
            self->rotationAngle -= 0x1388;
            self->actor.scale.x = self->actor.scale.z = sDamageAnimXZScales[self->actionTimer];
            self->actor.scale.y = sDamageAnimYScales[self->actionTimer];

            if (EN_NEO_REEBA_IS_LARGE(&self->actor)) {
                self->actor.scale.x *= 1.5f;
                self->actor.scale.y *= 1.5f;
                self->actor.scale.z *= 1.5f;
            }
        }

        if (self->drawEffectType == ACTOR_DRAW_DMGEFF_FIRE) {
            f32 target = 1.2f;

            if (EN_NEO_REEBA_IS_LARGE(&self->actor)) {
                target *= 1.5f;
            }

            Math_SmoothStepToF(&self->drawEffectScale, target, 0.5f, 0.3f, 0.0f);
        } else {
            f32 target = 1.6f;

            if (EN_NEO_REEBA_IS_LARGE(&self->actor)) {
                target *= 1.5f;
            }

            Math_SmoothStepToF(&self->drawEffectScale, target, 0.5f, 0.3f, 0.0f);
        }
        self->actionTimer--;
    }
}

void EnNeoReeba_SpawnIce(EnNeoReeba* self, PlayState* play) {
    static Color_RGBA8 sIcePrimColor = { 170, 255, 255, 255 };
    static Color_RGBA8 sIceEnvColor = { 200, 200, 255, 255 };
    static Vec3fCtor sIceAccel(0.0f, -1.0f, 0.0f);
    Vec3f iceVelocity;
    f32 xVelocity;
    f32 zVelocity;
    s32 i;
    s16 yaw;
    s32 j;

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EV_ICE_BROKEN);

    for (i = 0; i < EN_NEO_REEBA_BODYPART_MAX; i++) {
        yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->bodyPartsPos[i]);
        xVelocity = Math_SinS(yaw) * 3.0f;
        zVelocity = Math_CosS(yaw) * 3.0f;

        for (j = 0; j < 4; j++) {
            iceVelocity.x = (FUN_001e8770() * 3.0f) + xVelocity;
            iceVelocity.z = (FUN_001e8770() * 3.0f) + zVelocity;
            iceVelocity.y = (Rand_ZeroOne() * 6.0f) + 4.0f;
            EffectSsEnIce_Spawn(play, &self->bodyPartsPos[i], 0.7f, &iceVelocity, &sIceAccel, &sIcePrimColor,
                                &sIceEnvColor, 30);
        }
    }
}
}
