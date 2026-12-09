/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Okuta/z_en_okuta.c.
 * Function bodies follow mm but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's (Grezzo's) edits:
 * - MM3D runs at 30 frames a second: frame counts are mm's times 3 / 2 (the projectile's timer 33, mm's 22;
 *   EnOkuta_SetupFloat's 12, mm's 8; EnOkuta_Die's steps through N64_FRAMES), and Animation_OnFrame is
 *   FUN_004cfac0(skelAnime, frame, 2.0f / 3).
 * - Animations and the skeleton are handles (gOctorokSkel and the gOctorok*Anim globals, this file's data), set up
 *   through FUN_004e7848; MM3D's skeleton has no root limb, so OCTOROK_LIMB_* and sLimbToBodyParts are mm's less one.
 * - MM3D keeps an effect in unk_998 (FUN_005dfc9c when the Octorok appears or respawns, freed in EnOkuta_Destroy,
 *   which also frees the skeleton and the projectile's model).
 * - The red Octorok does not die for good: EnOkuta_Die hides it and EnOkuta_WaitToRespawn (MM3D only) brings it back
 *   after 300 frames with its health and position reset, playing NA_SE_EN_SLIME_SURFACE.
 * - EnOkuta_SetupDamaged's color filter is 160 for 21 frames (mm's 255 for 11).
 * - EnOkuta_Shoot's dip after frame 13 is two phases (Math_SinF to frame 22, then Math_CosF).
 * - EnOkuta_OverrideLimbDraw and EnOkuta_PostLimbDraw take MM3D's matrix (MtxF, 3x4) and scale or read it directly;
 *   EnOkuta_OverrideLimbDraw inlines mm's EnOkuta_GetSnoutScale and in EnOkuta_Die adds timer * 2 / 3 to the frame.
 * - EnOkuta_SetupWaitToAppear is in z_en_okuta_2.cpp: the game calls it from EnOkuta_Hide and EnOkuta_WaitToRespawn
 *   but inlines it in EnOkuta_Init.
 * EnOkuta_Update and EnOkuta_Draw (with mm's EnOkuta_Freeze, EnOkuta_SpawnRipple and the damage handling they inline)
 * are not here yet; the profile (0x67FA44) is not ported, as no unit defines profiles.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Okuta/z_en_okuta.h"

extern "C" {

// MM3D runs at 30 frames a second: this is a count of its frames as the N64 game's, rounded to the nearest.
#define N64_FRAMES(x) ((s32)(((x) > 0) ? ((x) * 2.0f / 3.0f + 0.5f) : ((x) * 2.0f / 3.0f - 0.5f)))

void* gOctorokSkel = (void*)2;
struct AnimationHeader* gOctorokShootAnim = (struct AnimationHeader*)0;
struct AnimationHeader* gOctorokDieAnim = (struct AnimationHeader*)1;
struct AnimationHeader* gOctorokHideAnim = (struct AnimationHeader*)2;
struct AnimationHeader* gOctorokFloatAnim = (struct AnimationHeader*)3;
struct AnimationHeader* gOctorokAppearAnim = (struct AnimationHeader*)5;
struct AnimationHeader* gOctorokHitAnim = (struct AnimationHeader*)4;

static ColliderCylinderInit sProjectileCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK4,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_HARD,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 13, 20, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sOctorokCylinderInit = {
    {
        COL_MATERIAL_HIT0,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK1,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_HARD,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 20, 40, -30, { 0, 0, 0 } },
};

static CollisionCheckInfoInit sColChkInfoInit = { 4, 15, 60, 100 };

typedef enum EnOkutaDamageEffect {
    /* 0x0 */ EN_OKUTA_DMGEFF_NONE,
    /* 0x3 */ EN_OKUTA_DMGEFF_FREEZE = 0x3,
    /* 0x4 */ EN_OKUTA_DMGEFF_LIGHT_ORB
} EnOkutaDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Deku Stick     */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Explosives     */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Zora boomerang */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Hookshot       */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Goron punch    */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Sword          */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Fire arrow     */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Ice arrow      */ DMG_ENTRY(2, EN_OKUTA_DMGEFF_FREEZE),
    /* Light arrow    */ DMG_ENTRY(2, EN_OKUTA_DMGEFF_LIGHT_ORB),
    /* Goron spikes   */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Deku spin      */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Deku bubble    */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, EN_OKUTA_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Zora barrier   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Normal shield  */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Light ray      */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Thrown object  */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Normal Roll    */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Unblockable    */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, EN_OKUTA_DMGEFF_NONE),
    /* Powder Keg     */ DMG_ENTRY(1, EN_OKUTA_DMGEFF_NONE),
};

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_OCTOROK, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 6500, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// Context: references the skeleton and appear-animation handles, the colliders' inits, the damage table, the
// collision info and the init chain, so the file's data lays out as the game's. Not matched: MM3D's model and effect
// setup after FUN_004e7848 (a model from FUN_00222240 and FUN_001f269c handed to the skeleton through two virtual
// calls, unk_020 bit 3, and unk_998 from FUN_005db548 with each of its entries scaled through virtual calls) is
// missing, and the projectile also sets the actor's byte at 0x1D7 to 2.
void EnOkuta_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnOkuta* self = (EnOkuta*)thisx;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 bgId;

    Actor_ProcessInitChain(thisx, sInitChain);
    self->numConsecutiveProjectiles = EN_OKUTA_GET_NUM_CONSECUTIVE_PROJECTILES(thisx);
    thisx->params &= 0xFF;

    if ((EN_OKUTA_GET_TYPE(thisx) == EN_OKUTA_TYPE_RED_OCTOROK) ||
        (EN_OKUTA_GET_TYPE(thisx) == EN_OKUTA_TYPE_BLUE_OCTOROK)) {
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sOctorokCylinderInit);
        CollisionCheck_SetInfo(&thisx->colChkInfo, &sDamageTable, &sColChkInfoInit);

        if (self->numConsecutiveProjectiles == 0xFF || self->numConsecutiveProjectiles == 0) {
            self->numConsecutiveProjectiles = 1;
        }

        thisx->floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &thisx->floorPoly, &bgId, thisx, &thisx->world.pos);

        if (!BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, thisx->world.pos.x, thisx->world.pos.z, &waterSurface,
                                           &waterBox) ||
            waterSurface <= thisx->floorHeight) {
            Actor_Kill(thisx);
        } else {
            thisx->home.pos.y = waterSurface;
        }

        FUN_004e7848(thisx, play, &self->skelAnime, gOctorokSkel, gOctorokAppearAnim, self->jointTable,
                     self->morphTable, OCTOROK_LIMB_MAX - 1);

        if (EN_OKUTA_GET_TYPE(thisx) == EN_OKUTA_TYPE_BLUE_OCTOROK) {
            self->collider.base.colMaterial = COL_MATERIAL_HARD;
            self->collider.base.acFlags |= AC_HARD;
        }

        thisx->attentionRangeType = ATTENTION_RANGE_5;
        EnOkuta_SetupWaitToAppear(self);
    } else {
        FUN_001f4fec(thisx, play, &self->model, 1, 0);
        ActorShape_Init(&thisx->shape, 1100.0f, ActorShadow_DrawCircle, 18.0f);
        thisx->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sProjectileCylinderInit);
        Actor_ChangeCategory(play, &play->actorCtx, thisx, ACTORCAT_PROP);
        self->timer = 33;
        thisx->shape.rot.y = 0;
        thisx->world.rot.x = -thisx->shape.rot.x;
        thisx->shape.rot.x = 0;
        self->actionFunc = EnOkuta_Projectile_Fly;
        thisx->update = EnOkuta_Projectile_Update;
        thisx->speed = 10.0f;
    }
}
#endif

#ifdef NON_MATCHING
// 3 words off: the game stores NULL to unk_998 from r1, armcc from r0.
void EnOkuta_Destroy(Actor* thisx, PlayState* play) {
    EnOkuta* self = (EnOkuta*)thisx;

    Collider_DestroyCylinder(play, &self->collider);

    if (self->unk_998 != NULL) {
        FUN_005db6dc(FUN_00110220(), self->unk_998);
        self->unk_998 = NULL;
    }

    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, NULL);
}
#endif

static void EnOkuta_Thaw(EnOkuta* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_OKUTA_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->collider.base.colMaterial = COL_MATERIAL_HIT0;
    }
}

static void EnOkuta_SpawnBubbles(EnOkuta* self, PlayState* play) {
    s32 i;

    for (i = 0; i < 10; i++) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, -10.0f, 10.0f, 30.0f, 0.25f);
    }
}

static void EnOkuta_SpawnSmoke(Vec3f* pos, Vec3f* velocity, s16 scaleStep, PlayState* play) {
    static Color_RGBA8 sSmokePrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sSmokeEnvColor = { 150, 150, 150, 255 };

    func_800B0DE0(play, pos, velocity, &gZeroVec3f, &sSmokePrimColor, &sSmokeEnvColor, 400, scaleStep);
}

static void EnOkuta_SpawnSplash(EnOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 1300);
}

static void EnOkuta_SetupAppear(EnOkuta* self, PlayState* play) {
    self->actor.draw = EnOkuta_Draw;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Animation_PlayOnce(&self->skelAnime, &gOctorokAppearAnim);
    EnOkuta_SpawnBubbles(self, play);

    if (self->unk_998 != NULL) {
        FUN_005dfc9c(self->unk_998);
    }

    self->actionFunc = EnOkuta_Appear;
}

#ifdef NON_MATCHING
// 30 words off: the game tests the yaw difference with ldrh/sub/sxth and an abs (rsblt) against 0x4000; armcc
// forms a range check (sxtah, bhi). The bubble constants 10.0f and -10.0f sit in s16 and s17 the other way round.
void EnOkuta_WaitToAppear(EnOkuta* self, PlayState* play) {
    CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);

    if (self->actor.xzDistToPlayer < 480.0f && self->actor.xzDistToPlayer > 200.0f) {
        if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
            EnOkuta_SetupAppear(self, play);
        } else if (ABS_ALT((s16)(self->actor.yawTowardsPlayer - self->actor.world.rot.y)) < 0x4000 &&
                   play->bButtonAmmoPlusOne == 0) {
            EnOkuta_SetupAppear(self, play);
        }
    }
}
#endif

static void EnOkuta_SetupDamaged(EnOkuta* self) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gOctorokHitAnim, -5.0f);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->collider.base.acFlags &= ~AC_ON;
    Actor_SetScale(&self->actor, 0.01f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_DEAD1);
    self->actionFunc = EnOkuta_Damaged;
}

void EnOkuta_Frozen(EnOkuta* self, PlayState* play) {
    DECR(self->timer);

    if (self->timer == 0) {
        EnOkuta_Thaw(self, play);
        EnOkuta_SetupDamaged(self);
    }
}

void EnOkuta_SetupFloat(EnOkuta* self) {
    Animation_PlayLoop(&self->skelAnime, &gOctorokFloatAnim);

    // `EnOkuta_Float` uses `timer` to track how many times the float animation loops before shooting at the player.
    if (self->actionFunc == EnOkuta_Shoot) {
        self->timer = 12;
    } else {
        self->timer = 0;
    }

    self->actionFunc = EnOkuta_Float;
}

static f32 EnOkuta_GetFloatHeight(EnOkuta* self) {
    f32 height = self->actor.world.pos.y + self->actor.playerHeightRel + 60.0f;

    // `EnOkuta_Init` sets the Octorok's home y-position to be the water's surface, so this ensures that the Octorok
    // will always be either at the water's surface or below it.
    if (self->actor.home.pos.y < height) {
        return self->actor.home.pos.y;
    }

    return height;
}

static void EnOkuta_SetupHide(EnOkuta* self) {
    Animation_PlayOnce(&self->skelAnime, &gOctorokHideAnim);
    self->actionFunc = EnOkuta_Hide;
}

void EnOkuta_Float(EnOkuta* self, PlayState* play) {
    if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
        self->actor.world.pos.y = self->actor.home.pos.y;
    } else {
        self->actor.world.pos.y = EnOkuta_GetFloatHeight(self);
    }

    FUN_004cfab0(&self->skelAnime);

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        DECR(self->timer);
    }

    if (FUN_004cfac0(&self->skelAnime, 0.5f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_WATER_SLW);
    }

    if ((self->actor.xzDistToPlayer > 560.0f) ||
        ((self->actor.xzDistToPlayer < 160.0f) && (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK))) {
        EnOkuta_SetupHide(self);
    } else {
        s16 yawDiff = Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0xE38, 0x38E);

        if ((ABS_ALT(yawDiff) < 0x38E) && ((((EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK)) &&
                                            (self->timer == 0) && (self->actor.playerHeightRel < 120.0f)) ||
                                           ((EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_BLUE_OCTOROK) &&
                                            ((self->timer == 0) || (self->actor.xzDistToPlayer < 150.0f))))) {
            EnOkuta_SetupShoot(self, play);
        }
    }
}

static void EnOkuta_SpawnProjectile(EnOkuta* self, PlayState* play) {
    Vec3f pos;
    Vec3f velocity;
    f32 sin = Math_SinS(self->actor.shape.rot.y);
    f32 cos = Math_CosS(self->actor.shape.rot.y);

    pos.x = self->actor.world.pos.x + 25.0f * sin;
    pos.y = self->actor.world.pos.y - 6.0f;
    pos.z = self->actor.world.pos.z + 25.0f * cos;

    if (Actor_Spawn(&play->actorCtx, play, ACTOR_EN_OKUTA, pos.x, pos.y, pos.z, self->actor.shape.rot.x,
                    self->actor.shape.rot.y, self->actor.shape.rot.z,
                    EN_OKUTA_GET_TYPE(&self->actor) + EN_OKUTA_TYPE_PROJECTILE_BASE, 1) != NULL) {
        pos.x = self->actor.world.pos.x + (40.0f * sin);
        pos.z = self->actor.world.pos.z + (40.0f * cos);
        CopyF32(&pos.y, &self->actor.world.pos.y);

        velocity.x = 1.5f * sin;
        velocity.y = 0.0f;
        velocity.z = 1.5f * cos;

        EnOkuta_SpawnSmoke(&pos, &velocity, 20, play);
    }

    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_THROW);
}

void EnOkuta_SetupShoot(EnOkuta* self, PlayState* play) {
    Animation_PlayOnce(&self->skelAnime, &gOctorokShootAnim);

    if (self->actionFunc != EnOkuta_Shoot) {
        // `EnOkuta_Shoot` uses `timer` to track how many projectiles are remaining in the current "volley". The Octorok
        // will shoot at the player repeatedly, decrementing the `timer` variable after each shot, until it reaches 0.
        if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
            self->timer = self->numConsecutiveProjectiles;
        } else {
            self->timer = (560.0f - self->actor.xzDistToPlayer) * 0.005f + 1.0f;
        }
    }

    if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
        self->jumpHeight = self->actor.playerHeightRel + 20.0f;
        self->jumpHeight = CLAMP_MIN(self->jumpHeight, 10.0f);

        if (self->jumpHeight > 50.0f) {
            EnOkuta_SpawnSplash(self, play);
            Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
        }
    }

    self->actionFunc = EnOkuta_Shoot;
}

#ifdef NON_MATCHING
// Context: SetupShoot's other caller. Not matched (141 words off): register allocation and block order differ
// throughout.
void EnOkuta_Shoot(EnOkuta* self, PlayState* play) {
    f32 curFrame;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x71C);

    if (FUN_004cfab0(&self->skelAnime)) {
        DECR(self->timer);

        if (self->timer == 0) {
            if ((EN_OKUTA_GET_TYPE(&self->actor) != EN_OKUTA_TYPE_BLUE_OCTOROK) ||
                (self->actor.xzDistToPlayer > 150.0f)) {
                EnOkuta_SetupFloat(self);
            } else {
                EnOkuta_SetupShoot(self, play);
            }
        } else {
            EnOkuta_SetupShoot(self, play);
        }
    } else {
        if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
            curFrame = FUN_004ab850(&self->skelAnime);

            if (curFrame < 13.0f) {
                self->actor.world.pos.y = Math_SinF(0.2617889f * curFrame) * self->jumpHeight + self->actor.home.pos.y;
                self->actor.world.pos.y = CLAMP_MIN(self->actor.world.pos.y, self->actor.home.pos.y);
            } else {
                if (FUN_004ab850(&self->skelAnime) < 22.0f) {
                    self->actor.world.pos.y = self->actor.home.pos.y -
                                              self->jumpHeight * (Math_SinF((curFrame - 12.0f) * (M_PIf / 16)) * 0.3f);
                } else {
                    self->actor.world.pos.y = self->actor.home.pos.y -
                                              self->jumpHeight * (Math_CosF((curFrame - 21.0f) * (M_PIf / 16)) * 0.3f);
                }
                self->actor.world.pos.y = CLAMP_MAX(self->actor.world.pos.y, self->actor.home.pos.y);
            }

            if ((self->jumpHeight > 50.0f) && FUN_004cfac0(&self->skelAnime, 13.0f, 2.0f / 3)) {
                EnOkuta_SpawnSplash(self, play);
                Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
            }
        } else {
            self->actor.world.pos.y = EnOkuta_GetFloatHeight(self);

            if ((curFrame = FUN_004ab850(&self->skelAnime)) < 13.0f) {
                Player* player = GET_PLAYER(play);
                Vec3f targetPos;
                s16 pitch;

                CopyF32(&targetPos.x, &player->actor.world.pos.x);
                targetPos.y = player->actor.world.pos.y + 20.0f;
                CopyF32(&targetPos.z, &player->actor.world.pos.z);

                pitch = FUN_004e81bc(&self->actor, &targetPos);
                pitch = CLAMP(pitch, -0x2AAA, 0);

                self->actor.shape.rot.x = Math_SinF(0.2617889f * curFrame) * pitch;
            }
        }

        if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3)) {
            EnOkuta_SpawnProjectile(self, play);
        }
    }

    if ((EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) && (self->actor.xzDistToPlayer < 160.0f)) {
        EnOkuta_SetupHide(self);
    }
}
#endif

#ifdef NON_MATCHING
// 17 words off: MM3D keeps 30.0f in s17 and moves it to s16 for the bubbles, keeps self in r4 through the bubble loop
// and multiplies the scale by 0.5f and 0.01f apart; here self is copied to r6 and the two constants swap registers.
void EnOkuta_Hide(EnOkuta* self, PlayState* play) {
    Math_ApproachF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.5f, 30.0f);

    if (FUN_004cfab0(&self->skelAnime)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_WATER_MID);
        EnOkuta_SpawnBubbles(self, play);
        EnOkuta_SetupWaitToAppear(self);
    } else {
        f32 curFrame = FUN_004ab850(&self->skelAnime);

        if (curFrame >= 4.0f) {
            f32 scale = (6.0f - curFrame) * 0.5f;

            Actor_SetScale(&self->actor, scale * 0.01f);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_SINK);
    }

    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        EnOkuta_SpawnSplash(self, play);
    }
}
#endif

void EnOkuta_FrozenInIceBlock(EnOkuta* self, PlayState* play) {
    self->actor.colorFilterTimer = 15;

    if ((self->actor.child == NULL) || (self->actor.child->update == NULL)) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;

        if (Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 10.0f)) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            EnOkuta_SetupFloat(self);
        }
    }
}

static void EnOkuta_SetupDie(EnOkuta* self) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gOctorokDieAnim, -3.0f);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->timer = 0;
    self->actionFunc = EnOkuta_Die;
}

void EnOkuta_Damaged(EnOkuta* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            EnOkuta_SetupDie(self);
        } else {
            self->collider.base.acFlags |= AC_ON;
            EnOkuta_SetupFloat(self);
        }
    }

    Math_ApproachF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.5f, 5.0f);
}

#ifdef NON_MATCHING
// 57 words off: register allocation (self + 0x800 in r6 and the smoke colors' pointer in r5 in the game, the
// other way round here; the constants of the frame-count scaling in s0-s2 in another order).
void EnOkuta_Die(EnOkuta* self, PlayState* play) {
    static Vec3fCtor sBubbleAccel(0.0f, -0.5f, 0.0f);
    static Color_RGBA8 sBubblePrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sBubbleEnvColor = { 150, 150, 150, 0 };
    Vec3f velocity;
    Vec3f pos;
    s32 i;

    if (FUN_004cfab0(&self->skelAnime)) {
        self->timer++;
    }

    Math_ApproachF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.5f, 5.0f);

    if (self->timer == 8) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        pos.y = self->actor.world.pos.y + 40.0f;
        CopyF32(&pos.z, &self->actor.world.pos.z);

        velocity.x = 0.0f;
        velocity.y = -0.5f;
        velocity.z = 0.0f;

        EnOkuta_SpawnSmoke(&pos, &velocity, -20, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_DEAD2);
    }

    if (FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        EnOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    }

    if (self->timer < 5) {
        Actor_SetScale(&self->actor, ((N64_FRAMES(self->timer) * 0.25f) + 1.0f) * 0.01f);
        return;
    }

    if (self->timer < 9) {
        Actor_SetScale(&self->actor, (1.5f - ((N64_FRAMES(self->timer) - 3) * 0.2333f)) * 0.01f);
        return;
    }

    if (self->timer < 17) {
        Actor_SetScale(&self->actor, (((N64_FRAMES(self->timer) - 8) * 0.04f) + 0.8f) * 0.01f);
        return;
    }

    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.0005f)) {
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EN_COMMON_WATER_MID);
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0xA0);

        for (i = 0; i < 20; i++) {
            velocity.x = (Rand_ZeroOne() - 0.5f) * 7.0f;
            velocity.y = Rand_ZeroOne() * 7.0f;
            velocity.z = (Rand_ZeroOne() - 0.5f) * 7.0f;
            EffectSsDtBubble_SpawnCustomColor(play, &self->actor.world.pos, &velocity, &sBubbleAccel, &sBubblePrimColor,
                                              &sBubbleEnvColor, FUN_001f7488(100, 50), 25, false);
        }

        self->actor.draw = NULL;
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->drawDmgEffAlpha = 0.0f;
        self->actor.gravity = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.speed = 0.0f;
        self->collider.base.ocFlags1 &= ~OC1_ON;
        self->timer = 300;

        if (self->unk_998 != NULL) {
            FUN_005dfd80(self->unk_998);
        }

        self->actionFunc = EnOkuta_WaitToRespawn;
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
}
#endif

#ifdef NON_MATCHING
// 6 words off: the game reads timer into r1 and copies self to r4 after the test, armcc before.
void EnOkuta_WaitToRespawn(EnOkuta* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
        return;
    }

    self->actor.colChkInfo.health = sColChkInfoInit.health;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->timer = 0;
    self->actor.colorFilterTimer = 0;
    self->collider.base.ocFlags1 |= OC1_ON;
    self->collider.base.acFlags |= AC_ON;
    self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_SURFACE);

    if (self->unk_998 != NULL) {
        FUN_005dfc9c(self->unk_998);
    }

    EnOkuta_SetupWaitToAppear(self);
}
#endif

void EnOkuta_Appear(EnOkuta* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if ((self->actor.xzDistToPlayer < 160.0f) && (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK)) {
            EnOkuta_SetupHide(self);
        } else {
            EnOkuta_SetupFloat(self);
        }
    } else {
        f32 curFrame = FUN_004ab850(&self->skelAnime);

        if (curFrame <= 4.0f) {
            Actor_SetScale(&self->actor, curFrame * 0.25f * 0.01f);
        } else if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
            Actor_SetScale(&self->actor, 0.01f);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
    }

    if (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    }

    if ((FUN_004cfac0(&self->skelAnime, 3.0f, 2.0f / 3)) || (FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3))) {
        EnOkuta_SpawnSplash(self, play);
    }
}

void EnOkuta_Spin(EnOkuta* self, PlayState* play) {
    self->timer--;
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x400);

    if (FUN_004cfab0(&self->skelAnime)) {
        FUN_0048e844(&self->skelAnime, &gOctorokHitAnim, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, gOctorokHitAnim) - 3.0f, ANIMMODE_ONCE, -3.0f);
    }

    if (self->timer < 15) {
        self->actor.shape.rot.y += (s16)(Math_SinF(self->timer * (M_PIf / 30.0f)) * 2.0f / 3.0f * 0x2000);
    } else {
        self->actor.shape.rot.y += 0x2000 * 2.0f / 3.0f;
    }

    if (self->timer == 0) {
        EnOkuta_SetupFloat(self);
    }
}

#ifdef NON_MATCHING
// 10 words off: the game loads velocity x and y together (vldmia) and subtracts the gravity after squaring x;
// here velocity.y is updated first.
void EnOkuta_Projectile_Fly(EnOkuta* self, PlayState* play) {
    Vec3f fragmentPos;
    Player* player = GET_PLAYER(play);
    Vec3s shieldRot;

    self->timer--;

    if (self->timer < 0) {
        self->actor.velocity.y -= 0.5f;
        self->actor.world.rot.x =
            Math_Atan2S_XY(sqrtf(SQ(self->actor.velocity.x) + SQ(self->actor.velocity.z)), self->actor.velocity.y);
    }

    self->actor.home.rot.z += 0x1554;

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        (self->actor.bgCheckFlags & BGCHECKFLAG_CEILING) || (self->collider.base.atFlags & AT_HIT) ||
        (self->collider.base.acFlags & AC_HIT) || (self->collider.base.ocFlags1 & OC1_HIT) ||
        (self->actor.floorHeight == BGCHECK_Y_MIN)) {
        if (player->currentShield == PLAYER_SHIELD_HEROS_SHIELD) {
            if ((self->collider.base.atFlags & AT_HIT) && (self->collider.base.atFlags & AT_TYPE_ENEMY)) {
                if (self->collider.base.atFlags & AT_BOUNCED) {
                    self->collider.base.atFlags &= ~(AT_HIT | AT_BOUNCED | AT_TYPE_ENEMY);
                    self->collider.base.atFlags |= AT_TYPE_PLAYER;
                    self->collider.elem.atDmgInfo.dmgFlags = DMG_THROWN_OBJECT;
                    self->collider.elem.atDmgInfo.damage = 2;
                    FUN_002272ec(&player->shieldMf, &shieldRot, false);
                    self->actor.world.rot.y = shieldRot.y + 0x8000;
                    self->timer = 33;
                    return;
                }
            }
        }

        CopyF32(&fragmentPos.x, &self->actor.world.pos.x);
        fragmentPos.y = self->actor.world.pos.y + 11.0f;
        CopyF32(&fragmentPos.z, &self->actor.world.pos.z);
        EffectSsHahen_SpawnBurst(play, &fragmentPos, 6.0f, 0, 1, 2, 15, OBJECT_OKUTA, 10, 1);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EN_OCTAROCK_ROCK);

        if ((self->collider.base.atFlags & AT_HIT) && (self->collider.base.atFlags & AT_TYPE_ENEMY) &&
            !(self->collider.base.atFlags & AT_BOUNCED) &&
            (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_BLUE_PROJECTILE)) {
            func_800B8D98(play, &self->actor, 8.0f, self->actor.world.rot.y, 6.0f);
        }

        Actor_Kill(&self->actor);
    } else if (self->timer == -449) {
        Actor_Kill(&self->actor);
    }
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game moves play into r0 before copying &play->colChkCtx to r6 ahead of CollisionCheck_SetAT,
// armcc after.
void EnOkuta_Projectile_Update(Actor* thisx, PlayState* play) {
    EnOkuta* self = (EnOkuta*)thisx;
    Player* player = GET_PLAYER(play);
    Vec3f prevPos;
    s32 canRestorePrevPos = false;

    if (!(player->stateFlags1 & (PLAYER_STATE1_2 | PLAYER_STATE1_TALKING | PLAYER_STATE1_DEAD | PLAYER_STATE1_200 |
                                 PLAYER_STATE1_10000000 | PLAYER_STATE1_20000000))) {
        self->actionFunc(self, play);
        Actor_MoveWithoutGravity(thisx);
        Math_Vec3f_Copy(&prevPos, &thisx->world.pos);
        Actor_UpdateBgCheckInfo(play, thisx, 10.0f, 15.0f, 30.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4);

        if ((thisx->bgCheckFlags & BGCHECKFLAG_WALL) &&
            SurfaceType_IsIgnoredByProjectiles(&play->colCtx, thisx->wallPoly, thisx->wallBgId)) {
            canRestorePrevPos = true;
            thisx->bgCheckFlags &= ~BGCHECKFLAG_WALL;
        }

        if ((thisx->bgCheckFlags & BGCHECKFLAG_GROUND) &&
            SurfaceType_IsIgnoredByProjectiles(&play->colCtx, thisx->floorPoly, thisx->floorBgId)) {
            canRestorePrevPos = true;
            thisx->bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        }

        if (canRestorePrevPos && !(thisx->bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_WALL))) {
            Math_Vec3f_Copy(&thisx->world.pos, &prevPos);
        }

        Collider_UpdateCylinder(thisx, &self->collider);
        thisx->flags |= ACTOR_FLAG_SFX_FOR_PLAYER_BODY_HIT;
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

static s32 EnOkuta_GetSnoutScale(EnOkuta* self, f32 curFrame, Vec3f* scale) {
    if (self->actionFunc == EnOkuta_Float) {
        scale->z = scale->y = 1.0f;
        scale->x = Math_SinF((M_PIf / 16) * curFrame) * 0.4f + 1.0f;
    } else if (self->actionFunc == EnOkuta_Shoot) {
        if (curFrame < 5.0f) {
            scale->z = 1.0f;
            scale->x = scale->y = (curFrame * 0.25f) + 1.0f;
        } else if (curFrame < 7.0f) {
            scale->z = (curFrame - 4.0f) * 0.5f + 1.0f;
            scale->x = scale->y = 2.0f - (curFrame - 4.0f) * 0.5f;
        } else {
            scale->z = 2.0f - ((curFrame - 6.0f) * 0.0769f);
            scale->x = scale->y = 1.0f;
        }
    } else if (self->actionFunc == EnOkuta_Die) {
        if (curFrame >= 35.0f || curFrame < 25.0f) {
            return false;
        }

        if (curFrame < 27.0f) {
            scale->z = 1.0f;
            scale->x = scale->y = (curFrame - 24.0f) * 0.5f + 1.0f;
        } else if (curFrame < 30.0f) {
            scale->z = (curFrame - 26.0f) * 0.333f + 1.0f;
            scale->x = scale->y = 2.0f - (curFrame - 26.0f) * 0.333f;
        } else {
            scale->z = 2.0f - ((curFrame - 29.0f) * 0.2f);
            scale->x = scale->y = 1.0f;
        }
    } else {
        return false;
    }

    return true;
}

#ifdef NON_MATCHING
// 77 words off: the game scales the matrix loading all nine entries before it stores any, here entry by entry
// with the scale reloaded after each store.
s32 EnOkuta_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnOkuta* self = (EnOkuta*)thisx;
    s32 shouldScaleLimb = false;
    Vec3f scale;
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (self->actionFunc == EnOkuta_Die) {
        curFrame += self->timer * 2.0f / 3.0f;
    }

    if (limbIndex == OCTOROK_LIMB_HEAD - 1) {
        if (self->headScale.x != 1.0f || self->headScale.y != 1.0f || self->headScale.z != 1.0f) {
            Math_Vec3f_Copy(&scale, &self->headScale);
            shouldScaleLimb = true;
        }
    } else if (limbIndex == OCTOROK_LIMB_SNOUT - 1) {
        shouldScaleLimb = EnOkuta_GetSnoutScale(self, curFrame, &scale);
    }

    if (shouldScaleLimb) {
        mtx->mf[0][0] *= scale.x;
        mtx->mf[1][0] *= scale.x;
        mtx->mf[2][0] *= scale.x;
        mtx->mf[0][1] *= scale.y;
        mtx->mf[1][1] *= scale.y;
        mtx->mf[2][1] *= scale.y;
        mtx->mf[0][2] *= scale.z;
        mtx->mf[1][2] *= scale.z;
        mtx->mf[2][2] *= scale.z;
    }

    return false;
}
#endif

static s8 sLimbToBodyParts[OCTOROK_LIMB_MAX] = {
    EN_OKUTA_BODYPART_BODY,                // OCTOROK_LIMB_BODY
    BODYPART_NONE,                         // OCTOROK_LIMB_FRONT_LEFT_ARM_BASE
    BODYPART_NONE,                         // OCTOROK_LIMB_FRONT_LEFT_ARM_MIDDLE
    EN_OKUTA_BODYPART_FRONT_LEFT_ARM_END,  // OCTOROK_LIMB_FRONT_LEFT_ARM_END
    BODYPART_NONE,                         // OCTOROK_LIMB_FRONT_RIGHT_ARM_BASE
    BODYPART_NONE,                         // OCTOROK_LIMB_FRONT_RIGHT_ARM_MIDDLE
    EN_OKUTA_BODYPART_FRONT_RIGHT_ARM_END, // OCTOROK_LIMB_FRONT_RIGHT_ARM_END
    BODYPART_NONE,                         // OCTOROK_LIMB_BACK_LEFT_ARM_BASE
    BODYPART_NONE,                         // OCTOROK_LIMB_BACK_LEFT_ARM_MIDDLE
    EN_OKUTA_BODYPART_BACK_LEFT_ARM_END,   // OCTOROK_LIMB_BACK_LEFT_ARM_END
    BODYPART_NONE,                         // OCTOROK_LIMB_BACK_RIGHT_ARM_BASE
    BODYPART_NONE,                         // OCTOROK_LIMB_BACK_RIGHT_ARM_MIDDLE
    EN_OKUTA_BODYPART_BACK_RIGHT_ARM_END,  // OCTOROK_LIMB_BACK_RIGHT_ARM_END
    EN_OKUTA_BODYPART_HEAD,                // OCTOROK_LIMB_HEAD
    EN_OKUTA_BODYPART_SNOUT,               // OCTOROK_LIMB_SNOUT
};

/**
 * The last three elements of `bodyPartsPos` are not tied to any particular limb and are instead used to control the
 * placement of effects. The positions of these effects are offset by a certain amount from the Octorok's head limb.
 */
static Vec3f sEffectsBodyPartOffsets[3] = {
    { 1500.0f, 1000.0f, 0.0f },
    { -1500.0f, 1000.0f, 0.0f },
    { 0.0f, 1500.0f, -2000.0f },
};

#ifdef NON_MATCHING
// 11 words off: the game sets up FUN_00224540's dest and mtx arguments before src, armcc src first (as EnJso).
void EnOkuta_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnOkuta* self = (EnOkuta*)thisx;
    s32 bodyPartIndex = sLimbToBodyParts[limbIndex];
    s32 i;

    if (bodyPartIndex != BODYPART_NONE) {
        if (bodyPartIndex == EN_OKUTA_BODYPART_SNOUT) {
            self->bodyPartsPos[bodyPartIndex].x = mtx->mf[0][3] + mtx->mf[0][0] * 1500.0f;
            self->bodyPartsPos[bodyPartIndex].y = mtx->mf[1][3] + mtx->mf[1][0] * 1500.0f;
            self->bodyPartsPos[bodyPartIndex].z = mtx->mf[2][3] + mtx->mf[2][0] * 1500.0f;
        } else if (bodyPartIndex == EN_OKUTA_BODYPART_HEAD) {
            self->bodyPartsPos[bodyPartIndex].x = mtx->mf[0][3] + mtx->mf[0][1] * 2800.0f;
            self->bodyPartsPos[bodyPartIndex].y = mtx->mf[1][3] + mtx->mf[1][1] * 2800.0f;
            self->bodyPartsPos[bodyPartIndex].z = mtx->mf[2][3] + mtx->mf[2][1] * 2800.0f;
            bodyPartIndex++;

            for (i = 0; i < ARRAY_COUNT(sEffectsBodyPartOffsets); i++) {
                FUN_00224540(&self->bodyPartsPos[bodyPartIndex + i], mtx, &sEffectsBodyPartOffsets[i]);
            }
        } else {
            CopyF32(&self->bodyPartsPos[bodyPartIndex].x, &mtx->mf[0][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].y, &mtx->mf[1][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].z, &mtx->mf[2][3]);
        }
    }
}
#endif
}
