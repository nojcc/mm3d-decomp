/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the offset is multiplied by
 * the sine and cosine rather than they by it, and mm's sDust statics are sEnSnowmanDust here so that their names are
 * unique. MM3D's EnSnowman_ReadySnowball reads curFrame through FUN_004ab850 and checks frames with FUN_004cfab0 and
 * FUN_004cfac0(skel, frame, 2/3), and its EnSnowman_SetupThrowSnowball (static: MM3D inlines it) throws at frames 17
 * and 14.5 (mm's 21 and 16). EnSnowman_Melt fades both skeletons' models (FUN_001e4d54, FUN_005e7cdc) as the timer
 * runs down, its smoke steps are for 30 frames a second (from 57, 1/18 and 2/3 of mm's scale step), and scale.z copies
 * scale.x. EnSnowman_SetupCombine gives the combine 600 frames (mm's 400, scaled to 30 frames a second).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnSnowman_SetupReadySnowball, EnSnowman_SetupSubmerge, EnSnowman_Emerge, EnSnowman_Idle, EnSnowman_Submerge and
 * EnSnowman_Damaged update the skeleton with FUN_004cfab0 and take Animation_GetLastFrame as FUN_00240c08(skel, index),
 * and EnSnowman_SetupSubmerge's Animation_Change is FUN_0048e844 (the animation by handle).
 * EnSnowman_SetupReadySnowball and EnSnowman_SetupSubmerge are defined before their callers: MM3D inlines them in
 * EnSnowman_Emerge, EnSnowman_Idle and EnSnowman_Damaged, and calls them out of line elsewhere. EnSnowman_SetupIdle and
 * EnSnowman_SetupDead are static: MM3D inlines them. EnSnowman_SetupIdle idles for 90 frames (mm's 60).
 * EnSnowman_Emerge: the Eeno throws 5 snowballs before idling (mm's 3), and in the idle branch scale.y is set before
 * AC_ON (mm sets AC_ON first).
 * EnSnowman_Damaged: the spin is CLAMP_MAX(timer, 15) * 0x200 (mm's 10 and 0x300, for 30 frames a second).
 * The file's data is as the game's (0x6836A8-0x6837BC, then the two Vec3fCtor sAccel statics in .bss): mm's statics
 * at MM3D's values, sSnowballDLs and sSnowballFragmentDLs holding model indices, and sLimbToBodyParts for MM3D's
 * 9-limb skeleton. EnSnowman_Init (MM3D first kills the actor when FUN_0046bfd8 says so) makes the snowball models with
 * FUN_004ee530 and the two skeletons with FUN_004c3b88, and EnSnowman_Destroy frees them (FUN_001fd148,
 * FUN_004d196c). EnSnowman_Draw, EnSnowman_DrawSnowPile and EnSnowman_DrawSnowball draw with the actor's modelMtx;
 * EnSnowman_PostLimbDraw gets the limb's matrix and keeps the hand's in snowballMtx. EnSnowman_AbsorbEeno is static:
 * MM3D inlines it. It sets the smaller Eeno's target scale right after the larger one's (mm sets it last), and
 * EnSnowman_Combine compares the other Eeno's scale.x as greater than its own (mm: its own as less) and sets
 * eenoScale right after Actor_SetScale (mm: before EnSnowman_SetupMoveSnowPile). EnSnowman_Kill falls through to
 * Actor_Kill in the game (its tail branch made a NOP); the function table has that NOP as padding, so it is not in C.
 */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

static ColliderCylinderInit sEenoCylinderInit = {
    {
        COL_MATERIAL_HIT4,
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
    { 60, 80, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sSnowballCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 60, 80, 0, { 0, 0, 0 } },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_STUN),
    /* Deku Stick     */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Explosives     */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Zora boomerang */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Hookshot       */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_HOOKSHOT),
    /* Goron punch    */ DMG_ENTRY(2, EN_SNOWMAN_DMGEFF_NONE),
    /* Sword          */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Fire arrow     */ DMG_ENTRY(2, EN_SNOWMAN_DMGEFF_MELT),
    /* Ice arrow      */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Light arrow    */ DMG_ENTRY(2, EN_SNOWMAN_DMGEFF_LIGHT_ORB),
    /* Goron spikes   */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Deku spin      */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_STUN),
    /* Deku bubble    */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, EN_SNOWMAN_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_STUN),
    /* Zora barrier   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_ELECTRIC_STUN),
    /* Normal shield  */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Light ray      */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Thrown object  */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Normal Roll    */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Unblockable    */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, EN_SNOWMAN_DMGEFF_NONE),
    /* Powder Keg     */ DMG_ENTRY(1, EN_SNOWMAN_DMGEFF_NONE),
};

static CollisionCheckInfoInit sColChkInfoInit = { 2, 60, 80, 150 };

static Color_RGBA8 sEnSnowmanDustPrimColor = { 250, 250, 250, 255 };

static Color_RGBA8 sEnSnowmanDustEnvColor = { 180, 180, 180, 255 };

// Built by a constructor at start-up (Vec3fCtor; the file's static constructor, docs/compiler.md).
static Vec3fCtor sEnSnowmanDustVelocity(0.0f, 1.5f, 0.0f);

// MM3D's model indices (mm's gEenoSmallSnowballDL, gEenoLargeSnowballDL, gEenoSmallSnowballDL).
static s32 sSnowballDLs[] = { 6, 2, 6 };

// MM3D's model indices (mm's gEenoSnowballFragment1DL, 2 and 3).
static s32 sSnowballFragmentDLs[] = { 3, 4, 5 };

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_EENO, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 3000, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -1000, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// MM3D inlines EnSnowman_SetupMoveSnowPile here; it is out of line for its other callers.
void EnSnowman_Init(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;
    ZARInfo* zarInfo;
    s32 attackRange;

    if (FUN_0046bfd8(play)) {
        Actor_Kill(thisx);
        return;
    }

    Actor_ProcessInitChain(thisx, sInitChain);
    attackRange = EN_SNOWMAN_GET_ATTACK_RANGE(thisx);
    if (attackRange == 0xFF) {
        attackRange = 0;
    }

    thisx->params &= 7;
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004ee530(thisx, play, ARRAY_COUNT(sSnowballDLs), self->snowballModels, sSnowballDLs, 1);
    if (EN_SNOWMAN_GET_TYPE(thisx) < EN_SNOWMAN_TYPE_SMALL_SNOWBALL) {
        FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), thisx->unk_17C,
                     EENO_ANIM_EMERGE, self->jointTable, self->morphTable, EENO_LIMB_MAX);
        FUN_004c3b88(zarInfo, play, &self->snowPileSkelAnime, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), thisx->unk_17C,
                     EENO_SNOW_PILE_ANIM_MOVE, self->snowPileJointTable, self->snowPileMorphTable,
                     EENO_SNOW_PILE_LIMB_MAX);
        thisx->unk_020[0] |= 8;
        CollisionCheck_SetInfo(&thisx->colChkInfo, &sDamageTable, &sColChkInfoInit);
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEenoCylinderInit);
        if (EN_SNOWMAN_GET_TYPE(thisx) == EN_SNOWMAN_TYPE_LARGE) {
            thisx->flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            Actor_SpawnAsChild(&play->actorCtx, thisx, play, ACTOR_EN_SNOWMAN, thisx->world.pos.x, thisx->world.pos.y,
                               thisx->world.pos.z, 0, 0, 0, EN_SNOWMAN_TYPE_SPLIT);
            thisx->parent = Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_EN_SNOWMAN, thisx->world.pos.x,
                                                          thisx->world.pos.y, thisx->world.pos.z, 0, 0, 0,
                                                          EN_SNOWMAN_TYPE_SPLIT, -1, thisx->halfDaysBits, NULL, 1);
            if ((thisx->child == NULL) || (thisx->parent == NULL)) {
                if (thisx->child != NULL) {
                    Actor_Kill(thisx->child);
                }

                if (thisx->parent != NULL) {
                    Actor_Kill(thisx->parent);
                }

                Actor_Kill(thisx);
                return;
            }

            // Makes each split Eeno the parent or child of other split Eenos
            thisx->parent->child = thisx;
            thisx->child->child = thisx->parent;
            thisx->parent->parent = thisx->child;
            Actor_SetScale(thisx, 0.02f);
        }

        self->eenoScale = thisx->scale.x * 100.0f;
        self->attackRange = (240.0f * self->eenoScale) + (attackRange * 0.1f * 40.0f);
        if (EN_SNOWMAN_GET_TYPE(thisx) == EN_SNOWMAN_TYPE_SPLIT) {
            EnSnowman_SetupSplitDoNothing(self);
        } else {
            EnSnowman_SetupMoveSnowPile(self);
        }
    } else {
        Player* player = GET_PLAYER(play);

        thisx->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sSnowballCylinderInit);
        thisx->world.rot.y = Actor_WorldYawTowardActor(thisx, &player->actor);
        thisx->velocity.y = (Actor_WorldDistXZToActor(thisx, &player->actor) * 0.035f) + -5.0f;
        thisx->velocity.y = CLAMP_MAX(thisx->velocity.y, 3.5f);
        if (EN_SNOWMAN_GET_TYPE(thisx) == EN_SNOWMAN_TYPE_SMALL_SNOWBALL) {
            thisx->speed = 15.0f;
        } else {
            thisx->speed = 22.5f;
            thisx->velocity.y *= 1.5f;
        }

        thisx->world.pos.x += thisx->speed * Math_SinS(thisx->world.rot.y);
        thisx->world.pos.y += thisx->velocity.y;
        thisx->world.pos.z += thisx->speed * Math_CosS(thisx->world.rot.y);

        if (EN_SNOWMAN_GET_TYPE(thisx) == EN_SNOWMAN_TYPE_SMALL_SNOWBALL) {
            self->collider.dim.radius = 8;
            self->collider.dim.height = 12;
            self->collider.dim.yShift = -6;
            ActorShape_Init(&thisx->shape, 0.0f, ActorShadow_DrawCircle, 10.0f);
        } else {
            self->collider.dim.radius = 50;
            self->collider.dim.height = 122;
            self->collider.dim.yShift = -8;
            self->collider.elem.atDmgInfo.damage = 16;
            thisx->world.pos.y -= 32.0f;
            Actor_SetScale(thisx, 0.006f);
            ActorShape_Init(&thisx->shape, 16000.0f / 3.0f, ActorShadow_DrawCircle, 170.0f);
            thisx->gravity = -1.5f;
        }

        thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        thisx->update = EnSnowman_UpdateSnowball;
        thisx->draw = EnSnowman_DrawSnowball;
        self->work.timer = 8;
    }
}
#endif

void EnSnowman_Destroy(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_001fd148(&self->snowPileSkelAnime);
    if (self->snowballModels[0] != NULL) {
        FUN_004d196c(thisx, &self->snowballModels[0], &self->snowballModels[1], &self->snowballModels[2], NULL);
    }
}

void EnSnowman_SpawnCircularDustEffect(EnSnowman* self, PlayState* play) {
    s16 angle = 0;
    Vec3f pos;
    f32 offset;
    s32 i;

    pos.y = (Rand_ZeroFloat(10.0f) * self->eenoScale) + self->actor.world.pos.y;
    for (i = 0; i < 16; i++) {
        offset = (Rand_ZeroFloat(10.0f) + 20.0f) * self->eenoScale;
        pos.x = (offset * Math_SinS(angle)) + self->actor.world.pos.x;
        pos.z = (offset * Math_CosS(angle)) + self->actor.world.pos.z;
        func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                      &sEnSnowmanDustEnvColor, self->eenoScale * 400.0f, 10);
        angle += 0x1000;
    }
}

#ifdef NON_MATCHING
// pos.y's Rand_ZeroFloat result and velocity.y swap s1 and s2, and i % 3's smull takes its registers in the other
// order.
void EnSnowman_SpawnBigSnowballFragmentEffects(EnSnowman* self, PlayState* play) {
    static Vec3fCtor sAccel(0.0f, -1.0f, 0.0f);
    s16 altitude;
    s16 azimuth;
    Vec3f pos;
    Vec3f velocity;
    f32 speed;
    s32 i;

    for (i = 0; i < 15; i++) {
        altitude = Rand_S16Offset(0x1800, 0x2800);
        azimuth = Rand_Next() >> 0x10;
        speed = Rand_ZeroFloat(3.0f) + 8.0f;
        velocity.x = (speed * Math_CosS(altitude)) * Math_SinS(azimuth);
        velocity.y = speed * Math_SinS(altitude);
        velocity.z = (speed * Math_CosS(altitude)) * Math_CosS(azimuth);
        pos.x = (Rand_ZeroFloat(10.0f) * velocity.x) + self->snowballPos.x;
        pos.y = (Rand_ZeroFloat(8.0f) * velocity.y) + self->snowballPos.y;
        pos.z = (Rand_ZeroFloat(10.0f) * velocity.z) + self->snowballPos.z;
        EffectSsHahen_Spawn(play, &pos, &velocity, &sAccel, 0,
                            Rand_S16Offset((((i % 3) * 50) + 50), (((i % 3) * 25) + 25)), OBJECT_SNOWMAN, 20,
                            sSnowballFragmentDLs[i % 3]);
    }

    func_800B0DE0(play, &self->snowballPos, &gZeroVec3f, &gZeroVec3f, &sEnSnowmanDustPrimColor, &sEnSnowmanDustEnvColor,
                  1000, 150);
}
#endif

static void EnSnowman_SetupThrowSnowball(EnSnowman* self) {
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Animation_PlayOnce(&self->skelAnime, &gEenoLargeSnowballThrowAnim);
        self->fwork.frameToThrowSnowball = 17.0f;
    } else {
        Animation_PlayOnce(&self->skelAnime, &gEenoThrowAnim);
        self->fwork.frameToThrowSnowball = 14.5f;
    }
    self->work.snowballsToThrowBeforeIdling--;
    self->actionFunc = EnSnowman_ThrowSnowball;
}

#ifdef NON_MATCHING
// 10 words off: the game branches from the wall-yaw and Rand_Next arms of the last else-if chain to one shared store
// and return; armcc copies the return into each arm. Its calls keep EnSnowman_SetupCombine out of line in
// EnSnowman_Submerge, as in the game.
static void EnSnowman_SetupEmerge(EnSnowman* self, PlayState* play) {
    Animation_PlayOnce(&self->skelAnime, &gEenoEmergeAnim);
    Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_SURFACE);
    self->collider.dim.radius = (s16)(self->eenoScale * 40.0f);
    self->collider.dim.height = (s16)(self->eenoScale * 25.0f);
    self->actor.draw = EnSnowman_Draw;
    self->actor.scale.y = self->actor.scale.x * 0.4f;
    self->actor.speed = 0.0f;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    EnSnowman_SpawnCircularDustEffect(self, play);
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = EnSnowman_Emerge;
}

void EnSnowman_MoveSnowPile(EnSnowman* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f combinePos;

    FUN_004cfab0(&self->snowPileSkelAnime);
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_YMAJIN_MOVE);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_YMAJIN_MINI_MOVE);
    }

    if (self->work.timer > 0) {
        self->work.timer--;
    }

    if (self->work.timer == 0) {
        self->collider.base.acFlags |= AC_ON;
    }

    if ((self->combineTimer == 0) && (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SPLIT)) {
        // Sets the combinePos to be the average position of all living split Eenos.
        if ((self->actor.parent->colChkInfo.health != 0) && (self->actor.child->colChkInfo.health != 0)) {
            combinePos.x =
                (self->actor.parent->world.pos.x + self->actor.child->world.pos.x + self->actor.world.pos.x) *
                (1.0f / 3.0f);
            combinePos.z =
                (self->actor.parent->world.pos.z + self->actor.child->world.pos.z + self->actor.world.pos.z) *
                (1.0f / 3.0f);
        } else if (self->actor.parent->colChkInfo.health != 0) {
            combinePos.x = (self->actor.parent->world.pos.x + self->actor.world.pos.x) / 2.0f;
            combinePos.z = (self->actor.parent->world.pos.z + self->actor.world.pos.z) / 2.0f;
        } else if (self->actor.child->colChkInfo.health != 0) {
            combinePos.x = (self->actor.child->world.pos.x + self->actor.world.pos.x) / 2.0f;
            combinePos.z = (self->actor.child->world.pos.z + self->actor.world.pos.z) / 2.0f;
        } else {
            CopyF32(&combinePos.x, &self->actor.world.pos.x);
            CopyF32(&combinePos.z, &self->actor.world.pos.z);
        }

        CopyF32(&combinePos.y, &self->actor.world.pos.y);
        EnSnowman_SetupCombine((EnSnowman*)self->actor.parent, play, &combinePos);
        EnSnowman_SetupCombine((EnSnowman*)self->actor.child, play, &combinePos);
        EnSnowman_SetupCombine(self, play, &combinePos);
    } else if ((self->work.timer == 0) && (fabsf(self->actor.playerHeightRel) < 60.0f) &&
               (self->actor.xzDistToPlayer < self->attackRange) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
               !(player->stateFlags1 & PLAYER_STATE1_800000)) {
        EnSnowman_SetupEmerge(self, play);
    } else if (self->snowPileTargetRotY != self->actor.shape.rot.y) {
        if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->snowPileTargetRotY, 0x100)) {
            self->turningOnSteepSlope = false;
        }

        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->snowPileTargetRotY = self->actor.wallYaw;
    } else if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 200.0f) {
        self->snowPileTargetRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos) + ((s32)Rand_Next() >> 0x14);
    } else if (Rand_ZeroOne() < 0.02f) {
        self->snowPileTargetRotY += (s16)(((Rand_Next() >> 0x13) + 0x1000) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
    }
}
#endif

void EnSnowman_SetupReadySnowball(EnSnowman* self) {
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        self->fwork.frameToStartHoldingSnowball = 15.0f;
        Animation_PlayOnce(&self->skelAnime, &gEenoLargeSnowballCreateAnim);
    } else {
        self->fwork.frameToStartHoldingSnowball = 6.0f;
        Animation_PlayOnce(&self->skelAnime, &gEenoSmallSnowballCreateAnim);
    }

    self->actionFunc = EnSnowman_ReadySnowball;
}

static void EnSnowman_SetupIdle(EnSnowman* self) {
    Animation_PlayLoop(&self->skelAnime, &gEenoIdleAnim);
    self->work.timer = 90;
    self->actionFunc = EnSnowman_Idle;
}

void EnSnowman_SetupSubmerge(EnSnowman* self, PlayState* play) {
    FUN_0048e844(&self->skelAnime, &gEenoEmergeAnim, -1.0f, FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE), 0.0f,
                 ANIMMODE_ONCE, -3.0f);
    EnSnowman_SpawnCircularDustEffect(self, play);
    Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_HIDE);
    self->actionFunc = EnSnowman_Submerge;
}

void EnSnowman_Emerge(EnSnowman* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_StepToF(&self->actor.scale.y, self->actor.scale.x,
                 (self->actor.scale.x * 0.6f) / FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE));
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
            EnSnowman_SetupSubmerge(self, play);
        } else if (!(player->stateFlags1 & PLAYER_STATE1_800000) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
            self->collider.base.acFlags |= AC_ON;
            self->work.snowballsToThrowBeforeIdling = 5;
            EnSnowman_SetupReadySnowball(self);
        } else {
            CopyF32(&self->actor.scale.y, &self->actor.scale.x);
            self->collider.base.acFlags |= AC_ON;
            EnSnowman_SetupIdle(self);
        }
    }
}

void EnSnowman_ReadySnowball(EnSnowman* self, PlayState* play) {
    Vec3f pos;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);
    if ((EN_SNOWMAN_GET_TYPE(&self->actor) != EN_SNOWMAN_TYPE_LARGE) && self->isHoldingSnowball &&
        ((play->gameplayFrames % 2) != 0)) {
        pos.x = Rand_CenteredFloat(10.0f) + self->snowballPos.x;
        pos.y = Rand_CenteredFloat(10.0f) + self->snowballPos.y;
        pos.z = Rand_CenteredFloat(10.0f) + self->snowballPos.z;
        func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                      &sEnSnowmanDustEnvColor, 500, 30);
    } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        if ((FUN_004ab850(&self->skelAnime) > 3.0f) && (FUN_004ab850(&self->skelAnime) < 14.0f) &&
            ((play->gameplayFrames % 2) != 0)) {
            pos.x =
                (self->actor.world.pos.x + (Math_SinS(self->actor.shape.rot.y) * 70.0f)) + Rand_CenteredFloat(40.0f);
            pos.y = self->actor.world.pos.y + Rand_CenteredFloat(20.0f);
            pos.z =
                (self->actor.world.pos.z + (Math_CosS(self->actor.shape.rot.y) * 70.0f)) + Rand_CenteredFloat(40.0f);
            func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                          &sEnSnowmanDustEnvColor, 1000, 150);
        }
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        EnSnowman_SetupThrowSnowball(self);
    } else if (FUN_004cfac0(&self->skelAnime, self->fwork.frameToStartHoldingSnowball, 2.0f / 3.0f)) {
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_HOLD_SNOW);
        } else {
            Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_MINI_HOLD);
        }

        self->isHoldingSnowball = true;
    }
}

void EnSnowman_Idle(EnSnowman* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->work.timer > 0) {
        self->work.timer--;
    } else {
        EnSnowman_SetupSubmerge(self, play);
    }
}

void EnSnowman_Submerge(EnSnowman* self, PlayState* play) {
    Math_StepToF(&self->actor.scale.y, self->actor.scale.x * 0.4f,
                 (self->actor.scale.x * 0.6f) / FUN_00240c08(&self->skelAnime, EENO_ANIM_EMERGE));

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
            self->actor.draw = EnSnowman_DrawSnowPile;
            self->collider.base.acFlags |= AC_ON;

            // Calling EnSnowman_SetupCombine while EnSnowman_Submerge is our actionFunc will result
            // in the broken target scale bug described in EnSnowman_SetupCombine.
            EnSnowman_SetupCombine(self, play, &self->combinePos);
        } else {
            EnSnowman_SetupMoveSnowPile(self);
        }
    }
}

void EnSnowman_Melt(EnSnowman* self, PlayState* play) {
    Vec3f smokeVelocity;
    Vec3f smokePos;

    self->work.timer--;
    FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
    FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->work.timer * (1.0f / 75.0f));
    FUN_001e4d54(FUN_001f26c8(self->snowPileSkelAnime.model), 4);
    FUN_005e7cdc(FUN_001f26c8(self->snowPileSkelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->work.timer * (1.0f / 75.0f));
    if ((self->work.timer >= 57) && !(self->work.timer & 1)) {
        smokeVelocity.y = (self->work.timer - 57) * (1.0f / 18.0f);
        smokeVelocity.x = Rand_CenteredFloat(1.5f) * smokeVelocity.y;
        smokeVelocity.z = Rand_CenteredFloat(1.5f) * smokeVelocity.y;
        smokeVelocity.y += 0.8f;
        smokePos.x = ((smokeVelocity.x >= 0.0f ? 1.0f : -1.0f) * Rand_ZeroFloat(20.0f) * self->eenoScale) +
                     self->actor.world.pos.x;
        smokePos.z = ((smokeVelocity.z >= 0.0f ? 1.0f : -1.0f) * Rand_ZeroFloat(20.0f) * self->eenoScale) +
                     self->actor.world.pos.z;
        smokePos.y = self->actor.world.pos.y + 3.0f;
        EffectSsIceSmoke_Spawn(play, &smokePos, &smokeVelocity, &gZeroVec3f, self->eenoScale * 300.0f);
    }

    if (self->work.timer == 0) {
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SPLIT) {
            EnSnowman_SetupSplitDoNothing(self);
        } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
            Actor_Kill(self->actor.parent);
            Actor_Kill(self->actor.child);
            Actor_Kill(&self->actor);
        } else {
            Actor_Kill(&self->actor);
        }
    }

    self->actor.scale.y = self->work.timer * (0.0002f * 2 / 3) * self->eenoScale;
    self->actor.scale.x = (self->eenoScale * (1.4f * 0.01f)) - (0.4f * self->actor.scale.y);
    self->actor.scale.z = self->actor.scale.x;
}

static void EnSnowman_SetupDead(EnSnowman* self) {
    self->drawDmgEffAlpha = 0.0f;
    self->actionFunc = EnSnowman_Dead;
}

void EnSnowman_Damaged(EnSnowman* self, PlayState* play) {
    s32 angularVelocityScale;

    FUN_004cfab0(&self->skelAnime);
    angularVelocityScale = CLAMP_MAX(self->work.timer, 15);
    self->actor.shape.rot.y += angularVelocityScale * 0x200;
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);

    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Math_StepToF(&self->actor.scale.y, 1.3f * 0.01f, 0.7f * 0.001f);
        CopyF32(&self->actor.scale.x, &self->actor.scale.y);
        CopyF32(&self->actor.scale.z, &self->actor.scale.y);
    }

    if (self->work.timer > 0) {
        self->work.timer--;
    } else if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_LARGE) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_YMAJIN_SPLIT);
        EnSnowman_SpawnCircularDustEffect(self, play);
        self->drawDmgEffAlpha = 0.0f;
        EnSnowman_CreateSplitEeno((EnSnowman*)self->actor.parent, &self->actor.world.pos,
                                  self->actor.shape.rot.y + 0x10000 / 3);
        EnSnowman_CreateSplitEeno((EnSnowman*)self->actor.child, &self->actor.world.pos,
                                  self->actor.shape.rot.y - 0x10000 / 3);
        EnSnowman_CreateSplitEeno(self, &self->actor.world.pos, self->actor.shape.rot.y);

        // This is a hack to reuse EnSnowman_SpawnBigSnowballFragmentEffects, since it
        // draws the fragments at snowballPos.
        Math_Vec3f_Copy(&self->snowballPos, &self->actor.world.pos);
        EnSnowman_SpawnBigSnowballFragmentEffects(self, play);
    } else if (self->actor.colChkInfo.health != 0) {
        self->collider.base.acFlags |= AC_ON;
        EnSnowman_SetupSubmerge(self, play);
    } else {
        EnSnowman_SetupDead(self);
    }
}

#ifdef NON_MATCHING
// The float registers through the loop's arithmetic are allocated otherwise.
void EnSnowman_Dead(EnSnowman* self, PlayState* play) {
    static Vec3fCtor sAccel(0.0f, -0.5f, 0.0f);
    Vec3f velocity;
    Vec3f pos;
    s16 altitude;
    s16 azimuth;
    f32 speed;
    s32 i;

    for (i = 0; i < 15; i++) {
        altitude = Rand_S16Offset(0x1000, 0x3000);
        azimuth = (Rand_Next() >> 0x10);
        speed = Rand_ZeroFloat(2.0f) + 4.0f;
        velocity.x = (speed * Math_CosS(altitude)) * Math_SinS(azimuth);
        velocity.y = speed * Math_SinS(altitude);
        velocity.z = (speed * Math_CosS(altitude)) * Math_CosS(azimuth);
        pos.x = (Rand_ZeroFloat(6.0f) * velocity.x) + self->actor.world.pos.x;
        pos.y = (Rand_ZeroFloat(3.0f) * velocity.y) + self->actor.world.pos.y;
        pos.z = (Rand_ZeroFloat(6.0f) * velocity.z) + self->actor.world.pos.z;
        EffectSsHahen_Spawn(play, &pos, &velocity, &sAccel, 0,
                            Rand_S16Offset((((i % 3) * 20) + 20), (((i % 3) * 10) + 10)), OBJECT_SNOWMAN, 20,
                            sSnowballFragmentDLs[i % 3]);
    }

    func_800B0DE0(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                  &sEnSnowmanDustEnvColor, 500, 30);
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EN_YMAJIN_DEAD_BREAK);
    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
    if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SPLIT) {
        EnSnowman_SetupSplitDoNothing(self);
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif

void EnSnowman_SetupCombine(EnSnowman* self, PlayState* play, Vec3f* combinePos) {
    if (self->actor.colChkInfo.health == 0) {
        self->combineState = 2;
    } else {
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        Math_Vec3f_Copy(&self->combinePos, combinePos);
        self->combineState = 1;

        if (self->actionFunc != EnSnowman_Submerge) {
            self->combineTimer = 600;
            self->fwork.targetScaleDuringCombine = 0.01f;
        }

        if (self->actor.draw == EnSnowman_DrawSnowPile) {
            self->actor.speed = 3.0f;
            self->actionFunc = EnSnowman_Combine;
        } else {
            self->isHoldingSnowball = false;
            self->actor.speed = 0.0f;
            EnSnowman_SetupSubmerge(self, play);
        }
    }
}

#ifdef NON_MATCHING
// The game loads the collider's radius, height and yShift with vldr in order; armcc loads yShift first and the other
// two with one vldmia. MM3D drops mm's NA_SE_IT_REFLECTION_WOOD sound.
void EnSnowman_UpdateSnowball(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;
    s16 scale;
    s32 i;

    if (self->work.timer > 0) {
        self->work.timer--;
    } else {
        self->collider.base.ocFlags1 |= OC1_ON;
    }

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        (self->actor.bgCheckFlags & BGCHECKFLAG_CEILING) || (self->collider.base.atFlags & AT_HIT) ||
        (self->collider.base.acFlags & AC_HIT) || (self->collider.base.ocFlags1 & OC1_HIT)) {
        if (EN_SNOWMAN_GET_TYPE(&self->actor) == EN_SNOWMAN_TYPE_SMALL_SNOWBALL) {
            scale = 10;
            for (i = 0; i < 3; i++) {
                EffectSsHahen_SpawnBurst(play, &thisx->world.pos, 5.0f, 0, scale, scale >> 1, 3, OBJECT_SNOWMAN, 20,
                                         sSnowballFragmentDLs[i]);
                scale *= 2;
            }

            func_800B0DE0(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                          &sEnSnowmanDustEnvColor, 500, 30);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_SMALL_SNOWBALL_BROKEN);
        } else {
            // EnSnowman_SpawnBigSnowballFragmentEffects only works with snowballPos, so we need
            // to copy the snowball actor's current position into snowballPos to make this work.
            Math_Vec3f_Copy(&self->snowballPos, &self->actor.world.pos);
            EnSnowman_SpawnBigSnowballFragmentEffects(self, play);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_SNOWBALL_BROKEN);
        }

        Actor_Kill(&self->actor);
        return;
    }

    self->actor.shape.rot.x += 0xF00;
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, self->collider.dim.radius * 0.6f,
                            self->collider.dim.height - self->collider.dim.yShift,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

// Maps a limb of MM3D's skeleton to its index in bodyPartsPos.
static s8 sLimbToBodyParts[EENO_LIMB_MAX] = {
    BODYPART_NONE, 4, BODYPART_NONE, BODYPART_NONE, 0, 1, BODYPART_NONE, 2, 3,
};

/**
 * The last five elements of the bodyPartsPos array are duplicates of the body
 * bottom limb, each offset by a certain certain amount.
 */
static Vec3f sBodyBottomBodyPartOffsets[] = {
    { 2000.0f, 3000.0f, 0.0f },  // EN_SNOWMAN_BODYPART_4
    { 2000.0f, -2000.0f, 0.0f }, // EN_SNOWMAN_BODYPART_5
    { 3000.0f, 0.0f, 0.0f },     // EN_SNOWMAN_BODYPART_6
    { 1000.0f, 0.0f, 3000.0f },  // EN_SNOWMAN_BODYPART_7
    { 1000.0f, 0.0f, -3000.0f }, // EN_SNOWMAN_BODYPART_8
};

#ifdef NON_MATCHING
// Natural C for MM3D's limb callback, which gets the limb's matrix (mtx) and keeps the right hand's, moved to the held
// snowball, in snowballMtx; it is here as context for the two tables above.
void EnSnowman_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnSnowman* self = (EnSnowman*)thisx;
    s8 bodyPartIndex = sLimbToBodyParts[limbIndex];
    s32 i;

    if (bodyPartIndex != BODYPART_NONE) {
        if (bodyPartIndex == EN_SNOWMAN_BODYPART_4) {
            for (i = EN_SNOWMAN_BODYPART_4; i < EN_SNOWMAN_BODYPART_MAX; i++) {
                FUN_00224540(&self->bodyPartsPos[i], mtx, &sBodyBottomBodyPartOffsets[i - EN_SNOWMAN_BODYPART_4]);
            }
        } else {
            CopyF32(&self->bodyPartsPos[bodyPartIndex].x, &mtx->mf[0][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].y, &mtx->mf[1][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].z, &mtx->mf[2][3]);
        }
    }

    if ((limbIndex == EENO_LIMB_RIGHT_HAND) && (self->isHoldingSnowball == true)) {
        MtxF* snowballMtx = &self->snowballMtx;
        Vec3f translation;

        FUN_001fe8a0(snowballMtx, mtx);
        if (EN_SNOWMAN_GET_TYPE(thisx) != EN_SNOWMAN_TYPE_LARGE) {
            translation.x = 800.0f;
            translation.y = -600.0f;
            translation.z = 0.0f;
            FUN_0020bba4(snowballMtx, snowballMtx, &translation);
        } else {
            s32 j;

            translation.x = 300.0f;
            translation.y = -2300.0f;
            translation.z = -1900.0f;
            FUN_0020bba4(snowballMtx, snowballMtx, &translation);
            for (j = 0; j < 3; j++) {
                for (i = 0; i < 3; i++) {
                    snowballMtx->mf[i][j] *= 0.3f;
                }
            }
        }

        CopyF32(&self->snowballPos.x, &self->snowballMtx.mf[0][3]);
        CopyF32(&self->snowballPos.y, &self->snowballMtx.mf[1][3]);
        CopyF32(&self->snowballPos.z, &self->snowballMtx.mf[2][3]);
    }
}
#endif

void EnSnowman_DrawSnowball(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;
    void* model = self->snowballModels[EN_SNOWMAN_GET_TYPE(thisx) - EN_SNOWMAN_TYPE_SMALL_SNOWBALL];

    FUN_001fe898(model, &thisx->modelMtx);
    FUN_0020a898(model, 0);
}

void EnSnowman_Draw(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, EnSnowman_PostLimbDraw, &self->actor, 0);
    FUN_0043f288(play, &self->actor, &thisx->modelMtx, self->bodyPartsPos, EN_SNOWMAN_BODYPART_MAX,
                 self->drawDmgEffScale * self->eenoScale, 0.0f, self->drawDmgEffAlpha, self->drawDmgEffType);
    if (self->isHoldingSnowball == true) {
        void* model = self->snowballModels[EN_SNOWMAN_GET_TYPE(&self->actor)];

        FUN_001fe898(model, &self->snowballMtx);
        FUN_0020a898(model, 0);
    }
}

void EnSnowman_DrawSnowPile(Actor* thisx, PlayState* play) {
    EnSnowman* self = (EnSnowman*)thisx;

    SkelAnime_DrawOpa(&self->snowPileSkelAnime, &thisx->modelMtx, NULL, NULL, &self->actor, 0);
}

void FUN_00251184(EnSnowman* self, PlayState* play) {
}

/**
 * Absorbs the smaller Eeno into the larger one. The smaller Eeno's target scale is set to
 * zero so it gradually disappears, and its collision is disabled, while the larger Eeno's
 * target scale increases.
 */
static void EnSnowman_AbsorbEeno(EnSnowman* smallerEeno, EnSnowman* largerEeno) {
    Actor_PlaySfx(&largerEeno->actor, NA_SE_EN_YMAJIN_UNITE);
    largerEeno->fwork.targetScaleDuringCombine += 0.005f;
    smallerEeno->fwork.targetScaleDuringCombine = 0.0f;
    smallerEeno->combineState = EN_SNOWMAN_COMBINE_STATE_BEING_ABSORBED_OR_DONE;
    smallerEeno->collider.base.ocFlags1 &= ~OC1_HIT;
    smallerEeno->collider.base.acFlags &= ~AC_HIT;
    smallerEeno->collider.base.ocFlags1 &= ~OC1_ON;
    smallerEeno->collider.base.acFlags &= ~AC_ON;
}

/**
 * Makes the small, split-off Eenos try to combine into a large Eeno by absorbing each other.
 */
void EnSnowman_Combine(EnSnowman* self, PlayState* play) {
    EnSnowman* parent;
    EnSnowman* child;

    FUN_004cfab0(&self->snowPileSkelAnime);
    parent = (EnSnowman*)self->actor.parent;
    child = (EnSnowman*)self->actor.child;
    Math_ScaledStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->combinePos), 0x1000);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
        if (self->collider.base.ocFlags1 & OC1_HIT) {
            if ((self->collider.base.oc == self->actor.parent) &&
                (parent->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE)) {
                if (self->actor.parent->scale.x > self->actor.scale.x) {
                    EnSnowman_AbsorbEeno(self, parent);
                } else {
                    EnSnowman_AbsorbEeno(parent, self);
                }
            } else if ((self->collider.base.oc == self->actor.child) &&
                       (child->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE)) {
                if (self->actor.child->scale.x > self->actor.scale.x) {
                    EnSnowman_AbsorbEeno(self, child);
                } else {
                    EnSnowman_AbsorbEeno(child, self);
                }
            }
        }

        if (parent->combineState == EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION) {
            EnSnowman_AbsorbEeno(parent, self);
        }

        if (child->combineState == EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION) {
            EnSnowman_AbsorbEeno(child, self);
        }
    }

    if ((self->combineTimer == 0) && (parent->fwork.targetScaleDuringCombine > 0.0f) &&
        (child->fwork.targetScaleDuringCombine > 0.0f) && (self->fwork.targetScaleDuringCombine < 0.011f) &&
        (self->combineState != EN_SNOWMAN_COMBINE_STATE_BEING_ABSORBED_OR_DONE)) {
        self->combineState = EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION;
        self->fwork.targetScaleDuringCombine = 0.0f;
    }

    if (FUN_00503b04(&self->actor, &self->combinePos) < 20.0f) {
        self->actor.speed = 0.0f;
    }

    if (Math_StepToF(&self->actor.scale.x, self->fwork.targetScaleDuringCombine, 0.0005f)) {
        if (self->fwork.targetScaleDuringCombine < 0.01f) {
            EnSnowman_SetupSplitDoNothing(self);
        } else if (self->fwork.targetScaleDuringCombine > 0.018f) {
            Actor_SetScale(&self->actor, 0.02f);
            self->eenoScale = 2.0f;
            self->actor.params = EN_SNOWMAN_TYPE_LARGE;
            self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            self->collider.base.ocFlags1 |= OC1_ON;
            self->combineState = EN_SNOWMAN_COMBINE_STATE_BEING_ABSORBED_OR_DONE;
            EnSnowman_SetupMoveSnowPile(self);
        }
    }

    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
}
}
