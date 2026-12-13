/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, MM3D's animations, which are
 * indices (FUN_0050f550, FUN_00515538, FUN_00516e28 with a play speed), its frames and steps scaled to 30 a second
 * (Animation_OnFrame is FUN_0022dc60 with a 2/3 step), and the byte at 0x281 MM3D sets with each change of
 * animation, set through the skeleton (EnPametfrogSkeleton). MM3D's attacks set that byte from sAttackUnk281 and
 * play at sAttackPlaySpeeds, which mm does not have; EnPametfrog_JumpToLink reads the frame through FUN_004d19ec;
 * EnPametfrog_SetupJumpToLink morphs into its loop (Animation_MorphToLoop, -2 frames) and EnPametfrog_SetupLookAround
 * and EnPametfrog_SetupMeleeAttack morph in where mm plays at once; EnPametfrog_LookAround starts the mini-boss music
 * with FUN_0043f6b4, which takes play.
 * EnPametfrog_SetupLookAround and EnPametfrog_JumpOnGround, which the game calls out of line, are in
 * z_en_pametfrog_4.cpp. EnPametfrog_StopCutscene, EnPametfrog_SetupLandOnSnapper, EnPametfrog_IdleWaterEffects,
 * EnPametfrog_SetupJumpToLink and EnPametfrog_SetupMeleeAttack are static: MM3D inlines them.
 * FUN_0045ccb8 is mm's EnPametfrog_Destroy; the game has four byte-identical copies, so it is not named.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

typedef enum GekkoDamageEffect {
    /* 0 */ GEKKO_DMGEFF_NONE,
    /* 1 */ GEKKO_DMGEFF_STUN,
    /* 2 */ GEKKO_DMGEFF_FIRE,
    /* 3 */ GEKKO_DMGEFF_ICE,
    /* 4 */ GEKKO_DMGEFF_LIGHT,
    /* 5 */ GEKKO_DMGEFF_ZORA_BARRIER
} EnPametfrogDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, GEKKO_DMGEFF_STUN),
    /* Deku Stick     */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Explosives     */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Zora boomerang */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Hookshot       */ DMG_ENTRY(0, GEKKO_DMGEFF_STUN),
    /* Goron punch    */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Sword          */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Fire arrow     */ DMG_ENTRY(2, GEKKO_DMGEFF_FIRE),
    /* Ice arrow      */ DMG_ENTRY(2, GEKKO_DMGEFF_ICE),
    /* Light arrow    */ DMG_ENTRY(2, GEKKO_DMGEFF_LIGHT),
    /* Goron spikes   */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Deku spin      */ DMG_ENTRY(0, GEKKO_DMGEFF_STUN),
    /* Deku bubble    */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, GEKKO_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, GEKKO_DMGEFF_STUN),
    /* Zora barrier   */ DMG_ENTRY(0, GEKKO_DMGEFF_ZORA_BARRIER),
    /* Normal shield  */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Light ray      */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Thrown object  */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
    /* Normal Roll    */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Unblockable    */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, GEKKO_DMGEFF_NONE),
    /* Powder Keg     */ DMG_ENTRY(1, GEKKO_DMGEFF_NONE),
};

static ColliderJntSphElementInit sJntSphElementsInit[2] = {
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 1, { { 0.0f, 0.0f, 0.0f }, 32.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x00, 0x04 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_WOOD,
            ACELEM_NONE,
            OCELEM_NONE,
        },
        { 1, { { 0.0f, 0.0f, 0.0f }, 25.0f }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT6,
        AT_NONE | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static CollisionCheckInfoInit sColChkInit = { 3, 30, 60, 50 };

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_GEKKO_SNAPPER, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(lockOnArrowOffset, -13221, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -1000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 7, ICHAIN_CONTINUE),
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_10, ICHAIN_STOP),
};

static s32 sIsFrogReturnedFlags[] = {
    WEEKEVENTREG_32_40,
    WEEKEVENTREG_32_80,
    WEEKEVENTREG_33_01,
    WEEKEVENTREG_33_02,
};

#ifdef NON_MATCHING
// EnPametfrog_Init: context for the unit's data (sInitChain, sColChkInit, sJntSphInit, sIsFrogReturnedFlags); near
// miss. MM3D builds the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and
// FUN_004c3b88: 21 limbs, animation 2) where mm calls SkelAnime_InitFlex, clears the byte at 0x281, copies the
// spheres' radii through core registers (mm's loop over the two elements, unrolled), passes Actor_Spawn its extra
// argument (1) and inlines EnPametfrog_SetupLookAround.
void EnPametfrog_Init(Actor* thisx, PlayState* play) {
    EnPametfrog* self = (EnPametfrog*)thisx;
    ZARInfo* zarInfo;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 55.0f);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInit);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skeleton.skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 GEKKO_ANIM_BOXING_STANCE, self->jointTable, self->morphTable, GEKKO_LIMB_MAX);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    Collider_InitAndSetJntSph(play, &self->collider, &self->actor, &sJntSphInit, self->colElement);
    self->params = CLAMP(thisx->params, 1, 4);
    if (Flags_GetClear(play, play->roomNum)) {
        Actor_Kill(&self->actor);
        if (!CHECK_WEEKEVENTREG(sIsFrogReturnedFlags[self->actor.params - 1])) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_MINIFROG, self->actor.world.pos.x, self->actor.world.pos.y,
                        self->actor.world.pos.z, 0, self->actor.shape.rot.y, 0, self->params, 1);
        }
    } else {
        CopyF32(&self->collider.elements[0].dim.worldSphere.radius, &self->collider.elements[0].dim.modelSphere.radius);
        CopyF32(&self->collider.elements[1].dim.worldSphere.radius, &self->collider.elements[1].dim.modelSphere.radius);

        if (Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_BIGPAMET, self->actor.world.pos.x,
                               self->actor.world.pos.y, self->actor.world.pos.z, 0, 0, 0, 0) == NULL) {
            Actor_Kill(&self->actor);
            return;
        }

        self->actor.params = GEKKO_PRE_SNAPPER;
        EnPametfrog_SetupLookAround(self);
    }
}
#endif

void FUN_0045ccb8(Actor* thisx, PlayState* play) {
    EnPametfrog* self = (EnPametfrog*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skeleton.skelAnime);
}

static void EnPametfrog_IdleWaterEffects(EnPametfrog* self, PlayState* play) {
    Vec3f pos;

    if ((self->actor.depthInWater > 0.0f) && ((play->gameplayFrames % 14) == 0)) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        CopyF32(&pos.z, &self->actor.world.pos.z);
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;
        EffectSsGRipple_Spawn(play, &pos, 150, 550, 0);
    }
}

void EnPametfrog_SetupRearOnSnapper(EnPametfrog* self) {
    if (self->actionFunc == EnPametfrog_RearOnSnapperRise) {
        FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_WIGGLE);
    } else if (self->actionFunc == EnPametfrog_RearOnSnapperWave) {
        FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_LAND_ON_SNAPPER);
    } else {
        FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_STANDING_IDLE);
    }

    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.params = GEKKO_ON_SNAPPER;
    self->actionFunc = EnPametfrog_RearOnSnapper;
}

static void EnPametfrog_StopCutscene(EnPametfrog* self, PlayState* play) {
    Camera* subCam;

    if (self->subCamId != SUB_CAM_ID_DONE) {
        subCam = Play_GetCamera(play, self->subCamId);
        Play_SetCameraAtEye(play, CAM_ID_MAIN, &subCam->at, &subCam->eye);
        self->subCamId = SUB_CAM_ID_DONE;
        CutsceneManager_Stop(self->csId);
        Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_END);
    }
}

void EnPametfrog_LandOnSnapper(EnPametfrog* self, PlayState* play) {
    if (SkelAnime_Update(&self->skeleton.skelAnime)) {
        EnPametfrog_StopCutscene(self, play);
        EnPametfrog_SetupRearOnSnapper(self);
    }
}

#ifdef NON_MATCHING
// EnPametfrog_JumpOnSnapper, with EnPametfrog_SetupLandOnSnapper inlined: 8 words off, from the registers of the
// sine's angle and the Snapper, which the game loads first. MM3D's arc is (9 - timer) * 0xAAA where mm's is
// (6 - timer) * 0x1000, its frames and steps scaled to 30 a second.
static void EnPametfrog_SetupLandOnSnapper(EnPametfrog* self) {
    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_FULL_FIST_PUMP);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.shape.rot.y = self->actor.child->shape.rot.y;
    self->actor.params = GEKKO_ON_SNAPPER;
    self->actionFunc = EnPametfrog_LandOnSnapper;
}

void EnPametfrog_JumpOnSnapper(EnPametfrog* self, PlayState* play) {
    f32 lerp;
    EnBigpamet* bigpamet;

    SkelAnime_Update(&self->skeleton.skelAnime);
    self->timer--;
    if (self->timer == 0) {
        EnPametfrog_SetupLandOnSnapper(self);
    } else {
        bigpamet = (EnBigpamet*)self->actor.child;
        lerp = 1.0f / self->timer;
        self->actor.world.pos.x -= (self->actor.world.pos.x - bigpamet->actor.world.pos.x) * lerp;
        self->actor.world.pos.z -= (self->actor.world.pos.z - bigpamet->actor.world.pos.z) * lerp;
        self->actor.world.pos.y =
            Math_SinS((9 - self->timer) * 0xAAA) * 65.0f + ((EnBigpamet*)self->actor.child)->unk_2AC;
    }
}
#endif

void EnPametfrog_RearOnSnapperWave(EnPametfrog* self, PlayState* play) {
    if (SkelAnime_Update(&self->skeleton.skelAnime) && (self->timer > 0)) {
        self->timer--;
        if (self->timer == 0) {
            EnPametfrog_SetupRearOnSnapper(self);
        }
    }
}

void EnPametfrog_RearOnSnapperRise(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skeleton.skelAnime);
    self->timer--;
    if (self->timer == 0) {
        EnPametfrog_SetupRearOnSnapper(self);
    } else {
        self->actor.world.pos.y =
            Math_SinS(self->timer * 0x888) * 100.0f + (((EnBigpamet*)self->actor.child)->unk_2AC + 46.0f);
    }
}

static void EnPametfrog_ShakeCamera(EnPametfrog* self, PlayState* play, f32 magShakeXZ, f32 magShakeY) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    s16 subCamYaw;
    Vec3f subCamEye;

    subCamYaw = BINANG_ROT180(Camera_GetCamDirYaw(subCam));
    subCamEye.x = (magShakeXZ * Math_SinS(subCamYaw)) + subCam->at.x;
    subCamEye.y = subCam->at.y + magShakeY;
    subCamEye.z = (magShakeXZ * Math_CosS(subCamYaw)) + subCam->at.z;
    Play_SetCameraAtEye(play, self->subCamId, &subCam->at, &subCamEye);
}

#ifdef NON_MATCHING
// EnPametfrog_DefeatSnapper, with EnPametfrog_ShakeCamera and EnPametfrog_SetupSpawnFrog inlined: context for the
// unit's data (sAccel's guard and object, sPrimColor, sEnvColor); not matched. MM3D's: 30 frames a second (the
// scale step and the shake two thirds of mm's, the frog's timer 60 where mm's is 40), no colorFilterTimer, the
// frog spawned at the active camera's yaw with Actor_Spawn's extra argument, the room's flags set through
// FUN_004efda4, and a splash (EffectSsGSplash_Spawn) and 15 bubbles (EffectSsDtBubble_SpawnCustomColor) in place of
// mm's 25 fragments (EffectSsHahen_Spawn), so sAccel is built but not read.
static void EnPametfrog_SetupSpawnFrog(EnPametfrog* self, PlayState* play) {
    static Vec3fCtor sAccel(0.0f, -0.5f, 0.0f);
    static Color_RGBA8 sPrimColor = { 250, 250, 250, 255 };
    static Color_RGBA8 sEnvColor = { 180, 180, 180, 255 };
    s16 yaw = BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)));
    Vec3f vec1;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    Color_RGBA8 primColor = { 255, 255, 255, 255 };
    Color_RGBA8 envColor = { 150, 150, 150, 0 };
    s32 i;

    Actor_Spawn(&play->actorCtx, play, ACTOR_EN_MINIFROG, self->actor.world.pos.x, self->actor.world.pos.y,
                self->actor.world.pos.z, 0, yaw, 0, self->params, 1);
    vec1.x = (Math_SinS(yaw) * 20.0f) + self->actor.world.pos.x;
    vec1.y = self->actor.world.pos.y + 25.0f;
    vec1.z = (Math_CosS(yaw) * 20.0f) + self->actor.world.pos.z;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    func_800B0DE0(play, &vec1, &gZeroVec3f, &gZeroVec3f, &sPrimColor, &sEnvColor, 800, 50);
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_NPC_APPEAR);
    FUN_004efda4(play, play->roomNum);

    CopyF32(&pos.x, &self->actor.world.pos.x);
    CopyF32(&pos.y, &self->actor.world.pos.y);
    CopyF32(&pos.z, &self->actor.world.pos.z);
    EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 1, 800);
    accel.x = 0.0f;
    accel.y = -0.8f;
    accel.z = 0.0f;
    for (i = 0; i < 15; i++) {
        velocity.x = (Rand_ZeroOne() * 2.5f + 2.0f) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1);
        velocity.z = (Rand_ZeroOne() * 2.5f + 2.0f) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1);
        velocity.y = Rand_ZeroOne() * 6.0f + 2.0f;
        EffectSsDtBubble_SpawnCustomColor(play, &pos, &velocity, &accel, &primColor, &envColor, Rand_S16Offset(40, 20),
                                          20, 0);
    }

    self->timer = 60;
    self->actionFunc = EnPametfrog_SpawnFrog;
}

void EnPametfrog_DefeatSnapper(EnPametfrog* self, PlayState* play) {
    self->timer--;
    Actor_SetScale(&self->actor, self->timer * (0.35f * 0.001f * 2.0f / 3.0f));
    EnPametfrog_ShakeCamera(self, play, (self->timer * 2.5f) + 75.0f, (self->timer * (1.0f / 3.0f)) + 10.0f);
    if (self->timer == 0) {
        EnPametfrog_SetupSpawnFrog(self, play);
    }
}
#endif

void EnPametfrog_SpawnFrog(EnPametfrog* self, PlayState* play) {
    f32 magShake;

    self->timer--;
    magShake = ((0.04f * (self->timer * (1.0f / 15.0f))) + 0.02f) + 1.0f;
    EnPametfrog_ShakeCamera(self, play, 75.0f * magShake, 10.0f * magShake);
    if (self->timer == 0) {
        EnPametfrog_StopCutscene(self, play);
        Actor_Kill(&self->actor);
    }
}

static void EnPametfrog_SetupJumpToLink(EnPametfrog* self) {
    Animation_MorphToLoop(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_FORWARD, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->collider.base.acFlags |= AC_ON;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnPametfrog_JumpToLink;
}

void EnPametfrog_LookAround(EnPametfrog* self, PlayState* play) {
    EnPametfrog_IdleWaterEffects(self, play);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x400, 0x80);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (SkelAnime_Update(&self->skeleton.skelAnime) && !Play_InCsMode(play)) {
        if (!self->unk_2AE) {
            FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
            self->unk_2AE = true;
        }
        EnPametfrog_SetupJumpToLink(self);
    }
}

static void EnPametfrog_SetupMeleeAttack(EnPametfrog* self) {
    FUN_00515538(&self->skeleton.skelAnime, GEKKO_ANIM_BOXING_STANCE, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->timer = 7;
    self->actor.speed = 0.0f;
    self->actionFunc = EnPametfrog_MeleeAttack;
}

void EnPametfrog_JumpToLink(EnPametfrog* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x80);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    SkelAnime_Update(&self->skeleton.skelAnime);
    EnPametfrog_JumpOnGround(self, play);
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        ((FUN_004d19ec(&self->skeleton.skelAnime) > 1.0f) && (FUN_004d19ec(&self->skeleton.skelAnime) < 12.0f))) {
        self->actor.speed = 8.0f;
    } else {
        self->actor.speed = 0.0f;
    }

    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->collider.base.ocFlags2 & OC2_HIT_PLAYER) &&
        Actor_IsFacingPlayer(&self->actor, 0x3000) &&
        ((FUN_004d19ec(&self->skeleton.skelAnime) <= 2.0f) || (FUN_004d19ec(&self->skeleton.skelAnime) >= 11.0f))) {
        EnPametfrog_SetupMeleeAttack(self);
    }
}

static AnimationHeader* sAttackAnimations[] = {
    GEKKO_ANIM_JAB_PUNCH,
    GEKKO_ANIM_HOOK_PUNCH,
    GEKKO_ANIM_KICK,
    GEKKO_ANIM_WINDUP_PUNCH,
};

static f32 sAttackPlaySpeeds[] = { 1.0f, 1.5f, 1.0f, 1.5f };

#ifdef NON_MATCHING
// EnPametfrog_MeleeAttack: near miss, 1 word long and 26 off. The byte at 0x281 is set through the skeleton's pointer
// (add r0, r4, #0x1F8 then strb [r0, #0x89]) where the game stores it from the actor (strb [r4, #0x281]); a direct
// store there instead keeps one zero in r5 for the ripple's life and the stance's clear, which the game makes afresh
// (11 off), and changes the clears of EnPametfrog_LookAround.
void EnPametfrog_MeleeAttack(EnPametfrog* self, PlayState* play) {
    static u8 sAttackUnk281[] = { 0, 1, 0, 1 };
    s32 attack;

    EnPametfrog_IdleWaterEffects(self, play);
    if (SkelAnime_Update(&self->skeleton.skelAnime)) {
        self->timer--;
        if (self->timer == 0) {
            EnPametfrog_SetupLookAround(self);
        } else if (self->timer == 6) {
            FUN_00515538(&self->skeleton.skelAnime, GEKKO_ANIM_BOXING_STANCE, -2.0f);
            EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
        } else {
            attack = (s32)Rand_ZeroFloat(4.0f) % 4;
            FUN_00516e28(&self->skeleton.skelAnime, sAttackAnimations[attack], sAttackPlaySpeeds[attack]);
            EnPametfrogSkeleton_SetUnk89(&self->skeleton, sAttackUnk281[attack]);
        }
    }

    if (((self->skeleton.skelAnime.animation == GEKKO_ANIM_JAB_PUNCH) &&
         FUN_0022dc60(&self->skeleton.skelAnime, 2.0f, 2.0f / 3)) ||
        ((self->skeleton.skelAnime.animation == GEKKO_ANIM_HOOK_PUNCH) &&
         FUN_0022dc60(&self->skeleton.skelAnime, 13.5f, 2.0f / 3)) ||
        ((self->skeleton.skelAnime.animation == GEKKO_ANIM_KICK) &&
         FUN_0022dc60(&self->skeleton.skelAnime, 2.0f, 2.0f / 3)) ||
        ((self->skeleton.skelAnime.animation == GEKKO_ANIM_WINDUP_PUNCH) &&
         FUN_0022dc60(&self->skeleton.skelAnime, 40.5f, 2.0f / 3))) {
        self->collider.base.atFlags |= AT_ON;
        if (self->skeleton.skelAnime.animation == GEKKO_ANIM_KICK) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_KICK);
        } else {
            Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_PUNCH1);
        }
    } else {
        self->collider.base.atFlags &= ~AT_ON;
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_RearOnSnapper, with EnPametfrog_SetupRearOnSnapperWave and EnPametfrog_SetupRearOnSnapperRise inlined:
// near miss, 6 off. The rearing point's y is added with the 10 in s1 where the game loads it into s0 first, and the
// wave's zero for the byte at 0x281 is made in r1 and stored after the timer's 23 where the game makes it in r0 and
// stores it at once. MM3D's waits are 23 and 15 frames (mm's 15 and 10), and it calls Actor_WorldPitchTowardPoint
// as FUN_004e81bc.
static void EnPametfrog_SetupRearOnSnapperWave(EnPametfrog* self) {
    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_ON_SNAPPER);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->timer = 23;
    self->actionFunc = EnPametfrog_RearOnSnapperWave;
}

static void EnPametfrog_SetupRearOnSnapperRise(EnPametfrog* self) {
    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_SQUEEZE);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->timer = 15;
    self->actor.params = GEKKO_REAR_ON_SNAPPER;
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->actor.shape.rot.y = self->actor.child->world.rot.y;
    self->actionFunc = EnPametfrog_RearOnSnapperRise;
}

void EnPametfrog_RearOnSnapper(EnPametfrog* self, PlayState* play) {
    Actor* actor;
    Vec3f rearingPoint;

    if (SkelAnime_Update(&self->skeleton.skelAnime)) {
        if (Rand_ZeroOne() < 0.5f) {
            FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_QUICK_FIST_PUMP);
        } else {
            FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_STANDING_IDLE);
        }
        EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    }

    actor = func_800BC270(play, &self->actor, 60.0f, 0x138B0);
    if (actor != NULL) {
        CopyF32(&rearingPoint.x, &self->actor.world.pos.x);
        rearingPoint.y = self->actor.world.pos.y + 10.0f;
        CopyF32(&rearingPoint.z, &self->actor.world.pos.z);
        if (actor->world.rot.x < FUN_004e81bc(actor, &rearingPoint)) {
            EnPametfrog_SetupRearOnSnapperWave(self);
        } else {
            EnPametfrog_SetupRearOnSnapperRise(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_DefeatGekko, with EnPametfrog_SetupDefeatSnapper inlined: near miss, 1 word short and 25 off, from
// the stack frame (44 bytes where the game's is 28) and the yaw's sign extension, which the game makes into r7 after
// the select. MM3D's: no colorFilterTimer; the camera looks at a point 10 above the Gekko (mm's its position itself)
// and the timer is 30 (mm's 20).
static void EnPametfrog_SetupDefeatSnapper(EnPametfrog* self, PlayState* play) {
    Vec3f subCamEye;
    Vec3f subCamAt;
    s16 yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    s16 yawDiff = self->actor.yawTowardsPlayer - yaw;

    yaw = (yawDiff > 0) ? (yaw - 0x2000) : (yaw + 0x2000);
    CopyF32(&subCamAt.x, &self->actor.world.pos.x);
    subCamAt.y = self->actor.world.pos.y;
    CopyF32(&subCamAt.z, &self->actor.world.pos.z);
    subCamAt.y += 10.0f;
    subCamEye.x = subCamAt.x + Math_SinS(yaw) * 150.0f;
    subCamEye.y = subCamAt.y + 20.0f;
    subCamEye.z = subCamAt.z + Math_CosS(yaw) * 150.0f;
    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCamEye);
    self->timer = 30;
    self->actionFunc = EnPametfrog_DefeatSnapper;
}

void EnPametfrog_DefeatGekko(EnPametfrog* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            EnPametfrog_SetupDefeatSnapper(self, play);
        }
    }
}
#endif

static void EnPametfrog_Thaw(EnPametfrog* self, PlayState* play) {
    self->freezeTimer = 0;
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider.base.colMaterial = COL_MATERIAL_HIT6;
        self->collider.elements[0].base.elemMaterial = ELEM_MATERIAL_UNK1;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, GEKKO_BODYPART_MAX, 2, 0.3f, 0.2f);
    }
}

static void EnPametfrog_SetupCutscene(EnPametfrog* self) {
    if (self->actor.colChkInfo.health == 0) {
        self->csId = self->actor.csId;
    } else {
        self->csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);
    }

    CutsceneManager_Queue(self->csId, 1);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actionFunc = EnPametfrog_PlayCutscene;
}

void EnPametfrog_Stun(EnPametfrog* self, PlayState* play) {
    self->freezeTimer--;
    if (self->freezeTimer == 0) {
        EnPametfrog_Thaw(self, play);
        EnPametfrog_SetupJumpToLink(self);
    } else if (self->freezeTimer == 118) {
        EnPametfrog_Thaw(self, play);
        self->actor.colorFilterTimer = 0;
        EnPametfrog_SetupCutscene(self);
    }
}

void EnPametfrog_Damage(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skeleton.skelAnime);
    self->timer--;
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (self->timer == 0) {
        if (self->actor.colChkInfo.health > 0) {
            EnPametfrog_SetupJumpToLink(self);
        } else {
            EnPametfrog_SetupCutscene(self);
        }
    }
}

static void EnPametfrog_JumpWaterEffects(EnPametfrog* self, PlayState* play) {
    Vec3f pos;

    if (self->actor.depthInWater > 0.0f) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        CopyF32(&pos.z, &self->actor.world.pos.z);
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;
        EffectSsGRipple_Spawn(play, &pos, 150, 550, 0);
        pos.y += 8.0f;
        EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 550);
    }
}

static void EnPametfrog_SetupFallOnGround(EnPametfrog* self, PlayState* play) {
    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_FALL_ON_GROUND);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.y += self->spinYaw;
    self->actor.shape.rot.z = 0;
    self->spinYaw = 0;
    self->timer = 8;
    EnPametfrog_Thaw(self, play);
    EnPametfrog_JumpWaterEffects(self, play);
    Actor_PlaySfx(&self->actor, NA_SE_EV_WALK_WATER);
    self->actionFunc = EnPametfrog_FallOnGround;
}

void EnPametfrog_FallInAir(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skeleton.skelAnime);
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            self->actor.gravity = -1.0f;
            self->actor.colChkInfo.mass = 50;
        }
    } else {
        self->spinYaw += 0xF00;
        if (self->subCamId != SUB_CAM_ID_DONE) {
            Play_SetCameraAtEye(play, self->subCamId, &self->actor.world.pos,
                                &Play_GetCamera(play, self->subCamId)->eye);
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            EnPametfrog_SetupFallOnGround(self, play);
        }
    }
}

static void EnPametfrog_SetupRunToSnapper(EnPametfrog* self) {
    FUN_0046bf8c(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_FORWARD, 2.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.params = GEKKO_RETURN_TO_SNAPPER;
    self->actionFunc = EnPametfrog_RunToSnapper;
}

void EnPametfrog_ClimbDownWall(EnPametfrog* self, PlayState* play) {
    s16 yaw;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnPametfrog_SetupRunToSnapper(self);
    } else if (self->actor.floorHeight == BGCHECK_Y_MIN) {
        yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
        self->actor.world.pos.x += 5.0f * Math_SinS(yaw);
        self->actor.world.pos.z += 5.0f * Math_CosS(yaw);
        if (self->actor.world.pos.y < (self->actor.home.pos.y - 5.0f)) {
            self->actor.world.pos.y = self->actor.home.pos.y;
        }
    }
}

#ifdef NON_MATCHING
// EnPametfrog_FallOnGround, with EnPametfrog_SetupRunToSnapper and EnPametfrog_SetupDefeatGekko inlined: near miss,
// 1 word short and 17 off, from the yaw's sign extension, which the game makes into r6 after the select (as in
// EnPametfrog_DefeatGekko). MM3D's: the timer 57 (mm's 38), and SetupRunToSnapper's Animation_Change is FUN_0046bf8c.
static void EnPametfrog_SetupDefeatGekko(EnPametfrog* self, PlayState* play) {
    Vec3f subCamEye;
    s16 yaw = FUN_004e81c4(self->actor.child, &self->actor.home.pos);
    s16 yawDiff = self->actor.yawTowardsPlayer - yaw;

    yaw = (yawDiff > 0) ? (yaw - 0x2000) : (yaw + 0x2000);
    subCamEye.x = self->actor.child->focus.pos.x + 150.0f * Math_SinS(yaw);
    subCamEye.y = self->actor.child->focus.pos.y + 20.0f;
    subCamEye.z = self->actor.child->focus.pos.z + 150.0f * Math_CosS(yaw);
    Play_SetCameraAtEye(play, self->subCamId, &self->actor.child->focus.pos, &subCamEye);
    self->actor.params = GEKKO_DEFEAT;
    self->timer = 57;
    self->actionFunc = EnPametfrog_DefeatGekko;
}

void EnPametfrog_FallOnGround(EnPametfrog* self, PlayState* play) {
    if (SkelAnime_Update(&self->skeleton.skelAnime)) {
        if (self->skeleton.skelAnime.animation == GEKKO_ANIM_FALL_ON_GROUND) {
            if (self->actor.colChkInfo.health == 0) {
                self->timer--;
                if (self->timer == 0) {
                    EnPametfrog_SetupDefeatGekko(self, play);
                }
            } else {
                FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_RECOVER);
                EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
            }
        } else {
            EnPametfrog_SetupRunToSnapper(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_RunToSnapper, with EnPametfrog_SetupJumpOnSnapper inlined: near miss, 3 off: the zero for the byte at
// 0x281 is made in r1 where the game uses r0. MM3D's: the morph is 9 frames and the timer 9 (mm's 6 and 6).
static void EnPametfrog_SetupJumpOnSnapper(EnPametfrog* self) {
    FUN_00515538(&self->skeleton.skelAnime, GEKKO_ANIM_STANDING_IDLE, 9.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->timer = 9;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->collider.base.acFlags &= ~AC_ON;
    self->actor.shape.rot.y = Actor_WorldYawTowardActor(&self->actor, self->actor.child);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.params = GEKKO_JUMP_ON_SNAPPER;
    Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_GREET);
    self->actionFunc = EnPametfrog_JumpOnSnapper;
}

void EnPametfrog_RunToSnapper(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skeleton.skelAnime);
    EnPametfrog_JumpOnGround(self, play);
    self->actor.shape.rot.y = Actor_WorldYawTowardActor(&self->actor, self->actor.child);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        ((FUN_004d19ec(&self->skeleton.skelAnime) > 1.0f) && (FUN_004d19ec(&self->skeleton.skelAnime) < 12.0f))) {
        self->actor.speed = 12.0f;
    } else {
        self->actor.speed = 0.0f;
    }

    if ((self->actor.child->params == 1) && (Actor_WorldDistXZToActor(&self->actor, self->actor.child) < 120.0f) &&
        FUN_0022dc60(&self->skeleton.skelAnime, 0.0f, 2.0f / 3)) {
        EnPametfrog_SetupJumpOnSnapper(self);
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_SetupFallInAir: near miss, 3 off: the float compare of xzDist with 0.001f has its two core registers
// the other way round. MM3D's: the timer 15 (mm's 10), and the colour filter at 160 for 21 frames (mm's 255 and 16).
void EnPametfrog_SetupFallInAir(EnPametfrog* self, PlayState* play) {
    s16 yaw;

    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_FALL_IN_AIR);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    if (self->actor.colChkInfo.health > 0) {
        self->actor.params = GEKKO_RETURN_TO_SNAPPER;
    }

    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->collider.base.acFlags &= ~AC_ON;
    self->timer = 15;
    if (self->actor.colChkInfo.health == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_DEAD);
    } else {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_DAMAGE);
    }

    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actor.world.pos.x += 30.0f * Math_SinS(yaw);
    self->actor.world.pos.z += 30.0f * Math_CosS(yaw);
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Vec3f subCamEye;
        f32 xzDist;

        xzDist = sqrtf(SQXZ(self->unk_2DC));
        if (xzDist > 0.001f) {
            xzDist = 200.0f / xzDist;
        } else {
            xzDist = 200.0f;
            self->unk_2DC.x = 1.0f;
            self->unk_2DC.z = 0.0f;
        }

        subCamEye.x = self->actor.world.pos.x + (xzDist * self->unk_2DC.x);
        subCamEye.y = (self->actor.world.pos.y + self->actor.home.pos.y) * 0.5f;
        subCamEye.z = self->actor.world.pos.z + (xzDist * self->unk_2DC.z);
        Play_SetCameraAtEye(play, self->subCamId, &self->actor.world.pos, &subCamEye);
    }

    self->actionFunc = EnPametfrog_FallInAir;
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_PlayCutscene, with EnPametfrog_SetupFallOffSnapper and EnPametfrog_SetupCallSnapper inlined: near
// miss, 3 off: the camera's point 45 above the Gekko is added with the 45 in s1 where the game loads it into s0
// first. MM3D's: CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1), the fall's timer
// is 45 (mm's 30), and the call morphs over 3 frames (FUN_00515538) where mm plays at once.

static void EnPametfrog_SetupFallOffSnapper(EnPametfrog* self, PlayState* play) {
    Vec3f subCamEye;
    s16 yaw;

    FUN_0050f550(&self->skeleton.skelAnime, GEKKO_ANIM_FALL_IN_AIR);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.params = GEKKO_FALL_OFF_SNAPPER;
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 15.0f;
    self->actor.world.rot.y = BINANG_ROT180(self->actor.child->world.rot.y);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->timer = 45;
    self->collider.base.ocFlags1 |= OC1_ON;
    yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    subCamEye.x = (Math_SinS(yaw) * 300.0f) + self->actor.focus.pos.x;
    subCamEye.y = self->actor.focus.pos.y + 100.0f;
    subCamEye.z = (Math_CosS(yaw) * 300.0f) + self->actor.focus.pos.z;
    Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCamEye);
    Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_DAMAGE);
    self->actionFunc = EnPametfrog_FallOffSnapper;
}

static void EnPametfrog_SetupCallSnapper(EnPametfrog* self, PlayState* play) {
    Vec3f subCamEye;
    Vec3f subCamAt;
    s16 yawDiff;

    FUN_00515538(&self->skeleton.skelAnime, GEKKO_ANIM_CALL, 3.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_GREET);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.colChkInfo.health = 6;
    self->actor.world.rot.y = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    if (yawDiff > 0) {
        self->actor.world.rot.y -= 0x2000;
    } else {
        self->actor.world.rot.y += 0x2000;
    }

    self->actor.shape.rot.y = self->actor.world.rot.y;
    CopyF32(&subCamAt.x, &self->actor.world.pos.x);
    CopyF32(&subCamAt.z, &self->actor.world.pos.z);
    subCamAt.y = self->actor.world.pos.y + 45.0f;
    subCamEye.x = subCamAt.x + (Math_SinS(self->actor.shape.rot.y) * 90.0f);
    subCamEye.z = subCamAt.z + (Math_CosS(self->actor.shape.rot.y) * 90.0f);
    subCamEye.y = subCamAt.y + 4.0f;

    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCamEye);
    self->timer = 0;
    self->actor.hintId = TATL_HINT_ID_GEKKO_GIANT_SLIME;
    self->actionFunc = EnPametfrog_CallSnapper;
}

void EnPametfrog_PlayCutscene(EnPametfrog* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_Start(self->csId, &self->actor);
        self->subCamId = CutsceneManager_GetCurrentSubCamId(self->csId);
        Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_WAIT);
        if (self->actor.colChkInfo.health == 0) {
            if (self->actor.params == GEKKO_PRE_SNAPPER) {
                EnPametfrog_SetupCallSnapper(self, play);
            } else {
                EnPametfrog_SetupFallInAir(self, play);
            }
        } else {
            EnPametfrog_SetupFallOffSnapper(self, play);
        }
    } else {
        CutsceneManager_Queue(self->csId, 1);
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_Update: near miss, 42 off: armcc copies self into a second register (r5) for the inlined
// EnPametfrog_SetupCutscene and swaps r7/r8 (self + 0xB00 and EnPametfrog_PlayCutscene's address); the
// drawDmgEffScale clamp is held in s16/s17 the other way round. MM3D's: FUN_002130a4 is CollisionCheck_SetOC.
void EnPametfrog_Update(Actor* thisx, PlayState* play) {
    EnPametfrog* self = (EnPametfrog*)thisx;
    f32 unk2C4;
    f32 wallCheckRadius;

    if (self->actor.params == GEKKO_CUTSCENE) {
        EnPametfrog_SetupCutscene(self);
    } else if (self->actionFunc != EnPametfrog_PlayCutscene) {
        EnPametfrog_ApplyDamageEffect(self, play);
    } else {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    self->actionFunc(self, play);

    if ((self->actionFunc != EnPametfrog_JumpOnSnapper) && (self->actionFunc != EnPametfrog_RearOnSnapperRise)) {
        if (self->actor.gravity < -0.1f) {
            Actor_MoveWithGravity(&self->actor);
            wallCheckRadius = (self->actionFunc == EnPametfrog_FallInAir) ? 3.0f : 15.0f;
            Actor_UpdateBgCheckInfo(play, &self->actor, 25.0f, wallCheckRadius, 3.0f,
                                    UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                        UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
        } else if (self->freezeTimer == 0) {
            Actor_MoveWithoutGravity(&self->actor);
            CopyF32(&self->actor.floorHeight, &self->actor.world.pos.y);
        }
    }

    if (self->collider.base.atFlags & AT_ON) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->collider.base.acFlags & AC_ON) {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->collider.base.ocFlags1 & OC1_ON) {
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->drawDmgEffAlpha > 0.0f) {
        if ((self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) &&
            (self->actionFunc != EnPametfrog_PlayCutscene)) {
            Math_StepToF(&self->drawDmgEffAlpha, 0.0f, 0.05f);
            unk2C4 = ((self->drawDmgEffAlpha + 1.0f) * 0.375f);
            self->drawDmgEffScale = unk2C4;
            self->drawDmgEffScale = unk2C4 > 0.75f ? 0.75f : self->drawDmgEffScale;
        } else if (!Math_StepToF(&self->drawDmgEffFrozenSteamScale, 0.75f, (3.0f / 160.0f))) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_FREEZE_SMALL);
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_SetupWallCrawl: near miss, 1 word short and 60 off: armcc hoists self + 0xB00 into r7 for the timer
// store and reads the three vectors from self where the game keeps self + 0x800 in r5 for them. MM3D's: the play
// speed of the crawl is set through FUN_004f7144 (one store the linker puts in place of the call) when the Gekko is
// already on the wall, func_8086A238 starts its matrix from a copy of the actor's at 0x14C (FUN_001fe8a0) and calls
// FUN_002272ec (mm's Matrix_MtxFToYXZRot), and the timer is the frame-scaled FUN_001f7488(35, 15).
// Used only by the near misses below.
static u8 EnPametfrog_Vec3fNormalize(Vec3f* vec) {
    f32 magnitude = Math3D_Vec3fMagnitude(vec);

    if (magnitude < 0.0001f) {
        return false;
    } else {
        Math_Vec3f_Scale(vec, 1.0f / magnitude);
        return true;
    }
}

static void func_8086A238(EnPametfrog* self) {
    MtxF unkMtx;

    FUN_001fe8a0(&unkMtx, &self->actor.modelMtx);
    CopyF32(&unkMtx.mf[0][0], &self->unk_2E8.x);
    CopyF32(&unkMtx.mf[1][0], &self->unk_2E8.y);
    CopyF32(&unkMtx.mf[2][0], &self->unk_2E8.z);
    CopyF32(&unkMtx.mf[0][1], &self->unk_2DC.x);
    CopyF32(&unkMtx.mf[1][1], &self->unk_2DC.y);
    CopyF32(&unkMtx.mf[2][1], &self->unk_2DC.z);
    CopyF32(&unkMtx.mf[0][2], &self->unk_2D0.x);
    CopyF32(&unkMtx.mf[1][2], &self->unk_2D0.y);
    CopyF32(&unkMtx.mf[2][2], &self->unk_2D0.z);

    FUN_002272ec(&unkMtx, &self->actor.shape.rot, false);
    self->actor.world.rot.x = -self->actor.shape.rot.x;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.world.rot.z = self->actor.shape.rot.z;
}

void EnPametfrog_SetupWallCrawl(EnPametfrog* self) {
    if (self->actionFunc == EnPametfrog_JumpToWall) {
        FUN_00512ba4(&self->skeleton.skelAnime, 6);
        self->skeleton.skelAnime.playSpeed = 1.5f;
        EnPametfrogSkeleton_SetUnk89(&self->skeleton, 1);
        self->collider.base.acFlags |= AC_ON;
        CopyF32(&self->actor.world.pos.y, &self->actor.focus.pos.y);
        self->unk_2D0.x = 0.0f;
        self->unk_2D0.y = 1.0f;
        self->unk_2D0.z = 0.0f;
        self->actor.gravity = 0.0f;
        Math_Vec3f_Copy(&self->actor.colChkInfo.displacement, &gZeroVec3f);
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        self->unk_2DC.x = COLPOLY_GET_NORMAL(self->actor.wallPoly->normal.x);
        self->unk_2DC.y = COLPOLY_GET_NORMAL(self->actor.wallPoly->normal.y);
        self->unk_2DC.z = COLPOLY_GET_NORMAL(self->actor.wallPoly->normal.z);
        Math3D_Vec3f_Cross(&self->unk_2DC, &self->unk_2D0, &self->unk_2E8);
        EnPametfrog_Vec3fNormalize(&self->unk_2E8);
        Math3D_Vec3f_Cross(&self->unk_2E8, &self->unk_2DC, &self->unk_2D0);
        EnPametfrog_Vec3fNormalize(&self->unk_2D0);
        func_8086A238(self);
        self->actor.floorPoly = self->actor.wallPoly;
        self->wallPauseTimer = 10;
    } else {
        FUN_004f7144(&self->skeleton.skelAnime, 1.5f);
    }

    Actor_PlaySfx(&self->actor, 0x1000611);
    self->actor.speed = 8.0f;
    self->timer = FUN_001f7488(35, 15);
    self->actionFunc = EnPametfrog_WallCrawl;
}

// EnPametfrog_WallPause, with func_8086A238 inlined: near miss, 31 off: the game keeps self + 0x800 (the base of
// wallRotation's load) in r5 for the matrix's nine copies, where armcc reads them from self. MM3D's: the axis
// rotation is FUN_0022d578 into a matrix of its own, multiplied by FUN_00224540, and the 1-in-60 croak is 0.8 as mm's.
void EnPametfrog_WallPause(EnPametfrog* self, PlayState* play) {
    Vec3f vec;
    MtxF mtx;

    if (self->freezeTimer > 0) {
        self->freezeTimer--;
    } else {
        SkelAnime_Update(&self->skeleton.skelAnime);
        self->timer--;
        FUN_0022d578(&mtx, &self->unk_2DC, self->wallRotation);
        FUN_00224540(&vec, &mtx, &self->unk_2D0);
        Math_Vec3f_Copy(&self->unk_2D0, &vec);
        Math3D_Vec3f_Cross(&self->unk_2DC, &self->unk_2D0, &self->unk_2E8);
        func_8086A238(self);
        if (((play->gameplayFrames % 60) == 0) && (Rand_ZeroOne() < 0.8f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_REAL);
        }

        if (self->timer == 0) {
            EnPametfrog_SetupWallCrawl(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_PostLimbDraw: near miss, 15 off: MM3D's takes the limb's matrix, whose translation is the focus
// (copied through core registers) and whose Y axis times 2500 the first sphere's center (mm's Matrix_MultZero and
// Matrix_MultVecY); it has no body parts. armcc stores the center's y and z with one vstmia where the game keeps
// the three sums in s2, s1 and s3.
void EnPametfrog_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnPametfrog* self = (EnPametfrog*)thisx;
    Vec3f vec;
    Vec3f* center;

    if (limbIndex == GEKKO_LIMB_HEAD) {
        CopyF32(&self->actor.focus.pos.x, &mtx->mf[0][3]);
        CopyF32(&self->actor.focus.pos.y, &mtx->mf[1][3]);
        CopyF32(&self->actor.focus.pos.z, &mtx->mf[2][3]);
        self->actor.focus.rot.y = self->actor.shape.rot.y;
        vec.x = mtx->mf[0][3] + (mtx->mf[0][1] * 2500.0f);
        vec.y = mtx->mf[1][3] + (mtx->mf[1][1] * 2500.0f);
        vec.z = mtx->mf[2][3] + (mtx->mf[2][1] * 2500.0f);
        center = &self->collider.elements[0].dim.worldSphere.center;
        center->x = vec.x;
        center->y = vec.y;
        center->z = vec.z;
        center = &self->collider.elements[1].dim.worldSphere.center;
        center->x = self->actor.focus.pos.x + (Math_SinS(self->actor.shape.rot.y) * 35.0f);
        center->y = self->actor.focus.pos.y - 10.0f;
        center->z = self->actor.focus.pos.z + (Math_CosS(self->actor.shape.rot.y) * 35.0f);
    }
}

// EnPametfrog_Draw: near miss, 14 off: armcc forms &actor.modelMtx from r0 before the copy where the game uses r4,
// swaps s2/s3 in the last row of the rotation, and makes the zero arguments in r0 (game r1). MM3D's: the spin is a
// rotation about Y of a copy of the actor's matrix (FUN_001fe8a0, sinf/cosf) that is not used further, the
// skeleton is drawn from the actor's matrix (SkelAnime_DrawOpa) and FUN_0043f288 is mm's Actor_DrawDamageEffects
// with the matrix as third argument.
void EnPametfrog_Draw(Actor* thisx, PlayState* play) {
    EnPametfrog* self = (EnPametfrog*)thisx;
    MtxF mtx;
    f32 angle;
    f32 sin;
    f32 cos;
    f32 temp;
    s32 i;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    angle = BINANG_TO_RAD(self->spinYaw);
    if (angle != 0.0f) {
        sin = sinf(angle);
        cos = cosf(angle);
        for (i = 0; i < 3; i++) {
            temp = mtx.mf[i][0];
            mtx.mf[i][0] = (temp * cos) - (mtx.mf[i][2] * sin);
            mtx.mf[i][2] = (temp * sin) + (mtx.mf[i][2] * cos);
        }
    }
    SkelAnime_DrawOpa(&self->skeleton.skelAnime, &self->actor.modelMtx, NULL, EnPametfrog_PostLimbDraw, &self->actor,
                      0);
    FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, GEKKO_BODYPART_MAX,
                 self->drawDmgEffScale, self->drawDmgEffFrozenSteamScale, self->drawDmgEffAlpha, self->drawDmgEffType);
}
#endif

#ifdef NON_MATCHING
// EnPametfrog_CallSnapper, with EnPametfrog_SetupSnapperSpawn and EnPametfrog_PlaceSnapper inlined: near miss,
// 4 words long and 50 off: the registers of BgCheck_EntityLineTest1's arguments and of the Snapper's position
// copies differ. MM3D's: the Snapper's floor height is copied through core registers, the shaking lasts 60 frames
// (mm's 40) and there is no rumble.

static void EnPametfrog_PlaceSnapper(EnPametfrog* self, PlayState* play) {
    CollisionPoly* poly;
    s32 bgId;
    Vec3f vec1;
    Vec3f vec2;
    Vec3f vec3;
    Actor* child;

    poly = NULL;
    self->actor.child->world.pos.x = (Math_SinS(self->actor.shape.rot.y) * 300.0f) + self->actor.world.pos.x;
    self->actor.child->world.pos.z = (Math_CosS(self->actor.shape.rot.y) * 300.0f) + self->actor.world.pos.z;
    self->actor.child->shape.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
    CopyF32(&vec2.x, &self->actor.child->world.pos.x);
    vec2.y = self->actor.child->world.pos.y + 50.0f;
    CopyF32(&vec2.z, &self->actor.child->world.pos.z);
    CopyF32(&vec3.x, &self->actor.child->world.pos.x);
    vec3.y = self->actor.child->world.pos.y - 150.0f;
    CopyF32(&vec3.z, &self->actor.child->world.pos.z);
    if (BgCheck_EntityLineTest1(&play->colCtx, &vec2, &vec3, &vec1, &poly, false, true, false, true, &bgId)) {
        CopyF32(&self->actor.child->floorHeight, &vec1.y);
    } else {
        CopyF32(&self->actor.child->floorHeight, &self->actor.home.pos.y);
    }

    child = self->actor.child;
    child->world.pos.y = child->floorHeight - 60.0f;
}

static void EnPametfrog_SetupSnapperSpawn(EnPametfrog* self, PlayState* play) {
    Vec3f subCamAt;
    Vec3f subCamEye;
    s16 yaw;

    EnPametfrog_PlaceSnapper(self, play);
    CopyF32(&subCamAt.x, &self->actor.child->world.pos.x);
    CopyF32(&subCamAt.z, &self->actor.child->world.pos.z);
    subCamAt.y = self->actor.child->floorHeight + 50.0f;
    if ((s16)(FUN_004e81c4(&self->actor, &self->actor.home.pos) - self->actor.shape.rot.y) > 0) {
        yaw = self->actor.child->shape.rot.y - 0x1000;
    } else {
        yaw = self->actor.child->shape.rot.y + 0x1000;
    }

    subCamEye.x = (Math_SinS(yaw) * 500.0f) + subCamAt.x;
    subCamEye.y = subCamAt.y + 55.0f;
    subCamEye.z = (Math_CosS(yaw) * 500.0f) + subCamAt.z;
    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCamEye);

    self->quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_6);
    Quake_SetSpeed(self->quakeIndex, 18000);
    Quake_SetPerturbations(self->quakeIndex, 2, 0, 0, 0);
    Quake_SetDuration(self->quakeIndex, 15);

    self->timer = 60;
    self->actionFunc = EnPametfrog_SnapperSpawn;
}

void EnPametfrog_CallSnapper(EnPametfrog* self, PlayState* play) {
    if (FUN_004cfab0(&self->skeleton.skelAnime)) {
        EnPametfrog_SetupSnapperSpawn(self, play);
    }
}
#endif

static void EnPametfrog_SetupTransitionGekkoSnapper(EnPametfrog* self, PlayState* play) {
    self->actor.params = GEKKO_GET_SNAPPER;
    Quake_RemoveRequest(self->quakeIndex);
    self->quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);
    Quake_SetSpeed(self->quakeIndex, 20000);
    Quake_SetPerturbations(self->quakeIndex, 17, 0, 0, 0);
    Quake_SetDuration(self->quakeIndex, 12);
    self->actionFunc = EnPametfrog_TransitionGekkoSnapper;
}

void EnPametfrog_SnapperSpawn(EnPametfrog* self, PlayState* play) {
    self->timer--;
    EnPametfrog_ShakeCamera(self, play, (f32)(self->timer * 5.0f) + 200.0f, ((f32)(self->timer * 2) * 0.625f) + -20.0f);
    if (self->timer == 0) {
        EnPametfrog_SetupTransitionGekkoSnapper(self, play);
    }
}

void EnPametfrog_TransitionGekkoSnapper(EnPametfrog* self, PlayState* play) {
    if (self->actor.params == GEKKO_INIT_SNAPPER) {
        FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
        EnPametfrog_SetupRunToSnapper(self);
    }
}

#ifdef NON_MATCHING
// EnPametfrog_FallOffSnapper and EnPametfrog_JumpToWall, with EnPametfrog_KeepOutOfCircle (MM3D only) and
// EnPametfrog_SetupJumpToWall inlined: near misses, 2 words long and 41 and 36 off: the game holds the circle's
// center in s17/s16 for the whole helper and clamps z with a float compare, where armcc keeps other registers and
// compares the bits. MM3D's: the fall spins at 2 pi / 9 a frame over a timer in ninths (mm's pi / 3, sixths), and
// the curFrame reads are FUN_004d19ec.
// MM3D only: pushes the Gekko out of the circle of radius 100 around (1230.89, -764) (nn::math's Atan2Rad, CosRad
// and SinRad, inlined).
static void EnPametfrog_KeepOutOfCircle(EnPametfrog* self) {
    f32 dx = self->actor.world.pos.x - 1230.89f;
    f32 dz = self->actor.world.pos.z - -764.0f;
    f32 angle;
    f32 cos;
    f32 sin;

    if ((SQ(dx) + SQ(dz)) < SQ(100.0f)) {
        angle = FUN_001ee31c(dz, dx) * (M_PIf / 128.0f);
        cos = FUN_0022d688(angle * (128.0f / M_PIf)) * 100.0f;
        sin = FUN_001ee2a0(angle * (128.0f / M_PIf)) * 100.0f;
        self->actor.world.pos.x = 1230.89f + cos;
        self->actor.world.pos.z = -764.0f + sin;
        self->actor.world.pos.z = (-764.0f < self->actor.world.pos.z) ? -764.0f : self->actor.world.pos.z;
    }
}

static void EnPametfrog_SetupJumpToWall(EnPametfrog* self) {
    FUN_0046bf8c(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_FORWARD, 2.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
    Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_VOICE2);
    self->actionFunc = EnPametfrog_JumpToWall;
}

void EnPametfrog_FallOffSnapper(EnPametfrog* self, PlayState* play) {
    f32 sin;

    SkelAnime_Update(&self->skeleton.skelAnime);
    self->actor.shape.rot.x += 0x800;
    self->actor.shape.rot.z += 0x1000;
    if (self->timer != 0) {
        self->timer--;
    }

    sin = Math_SinF(self->timer * (2.0f * M_PIf / 9.0f)) * ((0.02f * (self->timer * (1.0f / 9.0f))) + 0.005f) + 1.0f;
    EnPametfrog_ShakeCamera(self, play, 300.0f * sin, 100.0f * sin);
    EnPametfrog_KeepOutOfCircle(self);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnPametfrog_StopCutscene(self, play);
        EnPametfrog_SetupJumpToWall(self);
    }
}

void EnPametfrog_JumpToWall(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skeleton.skelAnime);
    EnPametfrog_JumpOnGround(self, play);
    EnPametfrog_KeepOutOfCircle(self);
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) &&
        (self->actor.wallBgId == BGCHECK_SCENE) && (COLPOLY_GET_NORMAL(self->actor.wallPoly->normal.y) < 0.5f)) {
        EnPametfrog_SetupWallCrawl(self);
    } else if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
               ((FUN_004d19ec(&self->skeleton.skelAnime) > 1.0f) &&
                (FUN_004d19ec(&self->skeleton.skelAnime) < 12.0f))) {
        self->actor.speed = 12.0f;
    } else {
        self->actor.speed = 0.0f;
    }
}
#endif

#ifdef NON_MATCHING
// func_8086A2CC: near miss, 22 off: VFP registers: the floor normal's three products go through s1/s2/s3 in another
// order and the acos result is compared from s0 where the game keeps it in s16. MM3D's: the rotation about the
// cross product is only made when it normalizes (FUN_0022d578 into a matrix of its own, then FUN_00224540), and
// FUN_0022de58 is mm's Math_FAcosF.
// EnPametfrog_WallCrawl, with EnPametfrog_SetupClimbDownWall, EnPametfrog_SetupWallPause and func_8086A238
// inlined: near miss, 1 word long and 102 off: the frame is 16 bytes larger and the locals sit in another order, and
// the inlined func_8086A238 reads the three vectors from self where the game uses self + 0x800 (r5). MM3D's: the
// climb down morphs over -2 frames, sets the velocity before the speed and gravity and is ANIMMODE_ONCE at the
// animation's last frame (FUN_00240c08); the pause plays at 2.25 (FUN_004f7144), lasts 23 frames (mm's 15) and
// turns by pi / 46 (mm's pi / 30) or a random angle over 23 frames; the step sound is on frame 15 (FUN_0022dc60).

s32 func_8086A2CC(EnPametfrog* self, CollisionPoly* floorPoly) {
    Vec3f floorNorm;
    MtxF mtx;
    Vec3f vec2;
    f32 rotation;
    f32 arg0;

    self->actor.floorPoly = floorPoly;
    floorNorm.x = COLPOLY_GET_NORMAL(floorPoly->normal.x);
    floorNorm.y = COLPOLY_GET_NORMAL(floorPoly->normal.y);
    floorNorm.z = COLPOLY_GET_NORMAL(floorPoly->normal.z);
    arg0 = DOTXYZ(floorNorm, self->unk_2DC);
    if (fabsf(arg0) >= 1.0f) {
        return false;
    }

    rotation = FUN_0022de58(arg0);
    if (rotation < 0.0001f) {
        return false;
    }

    Math3D_Vec3f_Cross(&self->unk_2DC, &floorNorm, &vec2);
    if (EnPametfrog_Vec3fNormalize(&vec2)) {
        FUN_0022d578(&mtx, &vec2, rotation);
    }
    FUN_00224540(&vec2, &mtx, &self->unk_2E8);
    Math_Vec3f_Copy(&self->unk_2E8, &vec2);
    Math3D_Vec3f_Cross(&self->unk_2E8, &floorNorm, &self->unk_2D0);
    EnPametfrog_Vec3fNormalize(&self->unk_2D0);
    Math_Vec3f_Copy(&self->unk_2DC, &floorNorm);
    return true;
}

static void EnPametfrog_SetupWallPause(EnPametfrog* self) {
    s32 pad;
    f32 randFloat;

    FUN_004f7144(&self->skeleton.skelAnime, 2.25f);
    self->actor.speed = 0.0f;
    if (self->timer != 0) {
        self->wallRotation = self->unk_2E8.y > 0.0f ? (M_PIf / 46) : (-M_PIf / 46);
    } else {
        randFloat = Rand_ZeroFloat(0x2000);
        self->wallRotation = ((Rand_ZeroOne() < 0.5f) ? -1 : 1) * (0x1000 + randFloat) * (M_PIf / (23 * 0x8000));
    }
    self->timer = 23;
    Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_RUNAWAY2);
    self->actionFunc = EnPametfrog_WallPause;
}

static void EnPametfrog_SetupClimbDownWall(EnPametfrog* self) {
    s16 yaw;

    FUN_0046bf8c(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_FORWARD, 0.0f, 0.0f,
                 FUN_00240c08(&self->skeleton.skelAnime, GEKKO_ANIM_JUMP_FORWARD), ANIMMODE_ONCE, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->actor.shape.rot.y = Actor_WorldYawTowardActor(&self->actor, self->actor.child);
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 5.0f;
    self->actor.gravity = -1.0f;
    self->actor.colChkInfo.mass = 50;
    self->collider.base.acFlags &= ~AC_ON;
    yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actor.world.pos.x += 30.0f * Math_SinS(yaw);
    self->actor.world.pos.z += 30.0f * Math_CosS(yaw);
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.params = GEKKO_RETURN_TO_SNAPPER;
    self->actionFunc = EnPametfrog_ClimbDownWall;
}

void EnPametfrog_WallCrawl(EnPametfrog* self, PlayState* play) {
    CollisionPoly* poly1 = NULL;
    CollisionPoly* poly2 = NULL;
    Vec3f vec1;
    Vec3f vec2;
    Vec3f worldPos1;
    Vec3f worldPos2;
    f32 doubleSpeedXZ;
    s32 bgId1;
    s32 bgId2;
    s32 isSuccess = false;

    if (self->freezeTimer > 0) {
        self->freezeTimer--;
    } else {
        SkelAnime_Update(&self->skeleton.skelAnime);
        self->timer--;
        self->actor.speed = 8.0f;
        doubleSpeedXZ = self->actor.speed * 2.0f;
        vec1.x = self->actor.world.pos.x + self->unk_2DC.x * 2.0f;
        vec1.y = self->actor.world.pos.y + self->unk_2DC.y * 2.0f;
        vec1.z = self->actor.world.pos.z + self->unk_2DC.z * 2.0f;
        vec2.x = self->actor.world.pos.x - self->unk_2DC.x * 25.0f;
        vec2.y = self->actor.world.pos.y - self->unk_2DC.y * 25.0f;
        vec2.z = self->actor.world.pos.z - self->unk_2DC.z * 25.0f;
        if (BgCheck_EntityLineTest1(&play->colCtx, &vec1, &vec2, &worldPos2, &poly2, true, true, true, true, &bgId2)) {
            vec2.x = self->unk_2D0.x * doubleSpeedXZ + vec1.x;
            vec2.y = self->unk_2D0.y * doubleSpeedXZ + vec1.y;
            vec2.z = self->unk_2D0.z * doubleSpeedXZ + vec1.z;
            if (BgCheck_EntityLineTest1(&play->colCtx, &vec1, &vec2, &worldPos1, &poly1, true, true, true, true,
                                        &bgId1)) {
                isSuccess = func_8086A2CC(self, poly1);
                Math_Vec3f_Copy(&self->actor.world.pos, &worldPos1);
                self->actor.floorBgId = bgId1;
                self->actor.speed = 0.0f;
            } else {
                if (self->actor.floorPoly != poly2) {
                    isSuccess = func_8086A2CC(self, poly2);
                }
                Math_Vec3f_Copy(&self->actor.world.pos, &worldPos2);
                self->actor.floorBgId = bgId2;
            }
        } else {
            EnPametfrog_SetupClimbDownWall(self);
        }

        if (isSuccess) {
            func_8086A238(self);
        }

        if (FUN_0022dc60(&self->skeleton.skelAnime, 15.0f, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_WALK);
        }

        if (((play->gameplayFrames % 60) == 0) && (Rand_ZeroOne() < 0.8f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_REAL);
        }

        if ((self->timer == 0) ||
            ((self->actor.world.pos.y < (self->actor.home.pos.y + 200.0f)) && (self->unk_2D0.y <= 0.0f))) {
            self->wallPauseTimer--;
            if (self->wallPauseTimer == 0) {
                EnPametfrog_SetupClimbDownWall(self);
            } else {
                EnPametfrog_SetupWallPause(self);
            }
        }
    }
}
#endif
}
