/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's calls:
 * EnSyatekiOkuta_Hide asks FUN_004cfac0 (Animation_OnFrame with its 2/3 step) where mm calls Animation_OnFrame,
 * and EnSyatekiOkuta_SetupDoNothing plays the appear animation by index (FUN_00516e28). EnSyatekiOkuta_SpawnSplash
 * and EnSyatekiOkuta_SetupDoNothing are static because MM3D inlines them.
 * EnSyatekiOkuta_Appear asks FUN_004cfac0 where mm calls Animation_OnFrame, and inlines the static
 * EnSyatekiOkuta_IsHiddenByAnotherOctorok and EnSyatekiOkuta_SetupFloat; EnSyatekiOkuta_Float inlines the static
 * EnSyatekiOkuta_SetupHide. Both setups call Actor_ChangeAnimationByInfo2 (MM3D's second
 * Actor_ChangeAnimationByInfo). EnSyatekiOkuta_Float compares the Shooting Gallery Man's octorokState with
 * SG_OCTO_STATE_INITIAL, 105 in MM3D where mm has 70 (times 1.5 for 30 frames a second; see z_en_syateki_man.h).
 * The file's data is MM3D's: sCylinderInit's dims are floats, and sAnimationInfo names the animations by index.
 * EnSyatekiOkuta_Init (NON_MATCHING) builds the skeleton from the object's archive (Actor_GetObjectZARInfo,
 * ZARInfo_GetCMBByIndex and FUN_0046bf14) where mm calls SkelAnime_Init, then makes the circle and cross models
 * (FUN_001f4fec; models 5 and 6 with material animations 3 and 4 when CFGU_SecureInfoGetRegion_ByValue returns 1 or 2,
 * else 3 and 4 with 1 and 2) and starts each model's material animation through its AnimPlayer (at the model's +0x98)
 * at speed 1 with no loop; it inlines EnSyatekiOkuta_SetupAttachToShootingGalleryMan. EnSyatekiOkuta_Destroy frees the
 * two models (FUN_004d196c) and the skeleton (FUN_001fd148); Collider_DestroyCylinder is a one-instruction function the
 * linker put in place. EnSyatekiOkuta_AttachToShootingGalleryMan inlines the static EnSyatekiOkuta_SetupDoNothing.
 * EnSyatekiOkuta_Die: sBubbleAccel is built on first use (a function-local static behind C++'s guard) where mm has
 * constant data; the frame checks are FUN_004cfac0's; the death timer's thresholds are 5, 9 and 17 (mm's 3, 6 and
 * 11, times 1.5) and each scale step reads the timer times 2/3 (mm's 20 frames a second), past one more frame of
 * the timer (3 and 8 where mm subtracts 2 and 5); the smoke is EnSyatekiOkuta_SpawnSmoke inlined; Rand_S16Offset
 * is FUN_001f7488.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * mm's Update, Draw and their helpers are not ported yet (MM3D's Draw draws the hit models; see README).
 */
#include "game/actors/En_Syateki_Okuta/z_en_syateki_okuta.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT3,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK1,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 20, 40, -30, { 0, 0, 0 } },
};

static AnimationInfo sAnimationInfo[SG_OCTO_ANIMINFO_MAX] = {
    { SG_OCTO_ANIM_SHOOT, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f },  // SG_OCTO_ANIMINFO_SHOOT
    { SG_OCTO_ANIM_DIE, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f },    // SG_OCTO_ANIMINFO_DIE
    { SG_OCTO_ANIM_HIDE, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f },   // SG_OCTO_ANIMINFO_HIDE
    { SG_OCTO_ANIM_FLOAT, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -1.0f },  // SG_OCTO_ANIMINFO_FLOAT
    { SG_OCTO_ANIM_APPEAR, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f }, // SG_OCTO_ANIMINFO_APPEAR
    { SG_OCTO_ANIM_HIT, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f },    // SG_OCTO_ANIMINFO_HIT
};

static void EnSyatekiOkuta_SetupAttachToShootingGalleryMan(EnSyatekiOkuta* self);

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_OCTOROK, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 6500, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// 8 words off, scheduling: the game sets FUN_0046bf14's animation (5) after the joint tables, stores
// FUN_001f4fec's stack arguments through r2 before it moves the actor into r0 (armcc: ip, after), and computes &bgId
// earlier for BgCheck_EntityRaycastFloor5.
void EnSyatekiOkuta_Init(Actor* thisx, PlayState* play) {
    EnSyatekiOkuta* self = (EnSyatekiOkuta*)thisx;
    WaterBox* waterbox;
    f32 ySurface;
    s32 bgId;
    ZARInfo* zarInfo;
    s32 circleModel;
    s32 crossModel;
    s32 circleAnim;
    s32 crossAnim;
    CmabResource* anim;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 SG_OCTO_ANIM_APPEAR, self->jointTable, self->morphTable, OCTOROK_LIMB_MAX);
    if ((CFGU_SecureInfoGetRegion_ByValue() == 2) || (CFGU_SecureInfoGetRegion_ByValue() == 1)) {
        circleModel = 5;
        crossModel = 6;
        circleAnim = 3;
        crossAnim = 4;
    } else {
        circleModel = 3;
        crossModel = 4;
        circleAnim = 1;
        crossAnim = 2;
    }
    FUN_001f4fec(&self->actor, play, &self->circleModel, circleModel, &self->crossModel, crossModel, NULL);
    anim = FUN_001f269c(zarInfo, circleAnim);
    self->circleModel->materialAnim->SetAnim(anim);
    self->circleModel->materialAnim->SetSpeed(1.0f);
    self->circleModel->materialAnim->SetLoop(false);
    anim = FUN_001f269c(zarInfo, crossAnim);
    self->crossModel->materialAnim->SetAnim(anim);
    self->crossModel->materialAnim->SetSpeed(1.0f);
    self->crossModel->materialAnim->SetLoop(false);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);

    self->actor.floorHeight =
        BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &self->actor.world.pos);

    if (!BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z, &ySurface,
                                       &waterbox) ||
        (ySurface <= self->actor.floorHeight)) {
        Actor_Kill(&self->actor);
    } else {
        self->actor.world.pos.y = self->actor.home.pos.y = ySurface;
    }

    self->deathTimer = 0;
    self->hitResultAlpha = 0;
    EnSyatekiOkuta_SetupAttachToShootingGalleryMan(self);
}
#endif

void EnSyatekiOkuta_Destroy(Actor* thisx, PlayState* play) {
    EnSyatekiOkuta* self = (EnSyatekiOkuta*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->crossModel, &self->circleModel, NULL);
    FUN_001fd148(&self->skelAnime);
}

static void EnSyatekiOkuta_SpawnSmoke(Vec3f* pos, Vec3f* velocity, s16 scaleStep, PlayState* play) {
    static Color_RGBA8 sSmokePrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sSmokeEnvColor = { 150, 150, 150, 255 };

    func_800B0DE0(play, pos, velocity, &gZeroVec3f, &sSmokePrimColor, &sSmokeEnvColor, 400, scaleStep);
}

static void EnSyatekiOkuta_SpawnSplash(EnSyatekiOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 800);
}

static void EnSyatekiOkuta_SetupDoNothing(EnSyatekiOkuta* self) {
    FUN_00516e28(&self->skelAnime, SG_OCTO_ANIM_APPEAR, 0.0f);
    self->actor.draw = NULL;
    Actor_SetScale(&self->actor, 0.01f);
    self->actionFunc = EnSyatekiOkuta_DoNothing;
}

static void EnSyatekiOkuta_SetupAttachToShootingGalleryMan(EnSyatekiOkuta* self) {
    FUN_00516e28(&self->skelAnime, SG_OCTO_ANIM_APPEAR, 0.0f);
    self->actor.draw = NULL;
    self->actionFunc = EnSyatekiOkuta_AttachToShootingGalleryMan;
}

void EnSyatekiOkuta_AttachToShootingGalleryMan(EnSyatekiOkuta* self, PlayState* play) {
    Actor* actorIt = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (actorIt != NULL) {
        if (actorIt->id == ACTOR_EN_SYATEKI_MAN) {
            self->actor.parent = actorIt;
            EnSyatekiOkuta_SetupDoNothing(self);
            break;
        }

        actorIt = actorIt->next;
    }
}

void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play) {
}

void EnSyatekiOkuta_Hide(EnSyatekiOkuta* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        EnSyatekiOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    } else if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnSyatekiOkuta_SetupDoNothing(self);
    }
}

static s32 EnSyatekiOkuta_IsHiddenByAnotherOctorok(EnSyatekiOkuta* self) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;
    s32 index = SG_OCTO_GET_INDEX(&self->actor);

    if ((index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_BACK, SG_OCTO_COL_CENTER)) ||
        (index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_CENTER, SG_OCTO_COL_CENTER))) {
        if (SG_OCTO_GET_TYPE(syatekiMan->octorokFlags, SG_OCTO_INDEX_DIRECTLY_IN_FRONT(index)) != SG_OCTO_TYPE_NONE) {
            return true;
        }

        if ((index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_BACK, SG_OCTO_COL_CENTER)) &&
            (SG_OCTO_GET_TYPE(syatekiMan->octorokFlags, SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_FRONT, SG_OCTO_COL_CENTER)) !=
             SG_OCTO_TYPE_NONE)) {
            return true;
        }
    }

    return false;
}

static void EnSyatekiOkuta_SetupFloat(EnSyatekiOkuta* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sAnimationInfo, SG_OCTO_ANIMINFO_FLOAT);
    self->actionFunc = EnSyatekiOkuta_Float;
}

static void EnSyatekiOkuta_SetupHide(EnSyatekiOkuta* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sAnimationInfo, SG_OCTO_ANIMINFO_HIDE);
    self->actionFunc = EnSyatekiOkuta_Hide;
}

void EnSyatekiOkuta_Appear(EnSyatekiOkuta* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        if (EnSyatekiOkuta_IsHiddenByAnotherOctorok(self)) {
            return;
        }

        EnSyatekiOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnSyatekiOkuta_SetupFloat(self);
    }
}

void EnSyatekiOkuta_Float(EnSyatekiOkuta* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if (syatekiMan->octorokState >= SG_OCTO_STATE_INITIAL) {
        EnSyatekiOkuta_SetupHide(self);
    }
}

#ifdef NON_MATCHING
// 19 words off: the game keeps play in r6 and the zero it stores in r7, armcc the reverse (play is copied for the
// inlined EnSyatekiOkuta_SpawnSmoke), and it loads 40.0f into s1 and world.pos.y into s0 where armcc swaps them.
void EnSyatekiOkuta_Die(EnSyatekiOkuta* self, PlayState* play) {
    static Vec3fCtor sBubbleAccel(0.0f, -0.5f, 0.0f);
    static Color_RGBA8 sBubblePrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sBubbleEnvColor = { 150, 150, 150, 0 };
    Vec3f velocity;
    Vec3f pos;
    s32 pad;
    s32 i;

    if (self->hitResultAlpha > 0) {
        self->hitResultAlpha -= 15;
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        if (self->deathTimer == 0) {
            CopyF32(&pos.x, &self->actor.world.pos.x);
            pos.y = self->actor.world.pos.y + 40.0f;
            CopyF32(&pos.z, &self->actor.world.pos.z);
            velocity.x = 0.0f;
            velocity.y = -0.5f;
            velocity.z = 0.0f;
            EnSyatekiOkuta_SpawnSmoke(&pos, &velocity, -20, play);
            Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_DEAD2);
        }

        self->deathTimer++;
    }

    if (FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        EnSyatekiOkuta_SpawnSplash(self, play);
    }

    if (self->deathTimer < 5) {
        Actor_SetScale(&self->actor, (((self->deathTimer * 2.0f / 3.0f) * 0.25f) + 1.0f) * 0.01f);
    } else if (self->deathTimer < 9) {
        Actor_SetScale(&self->actor, (1.5f - (((self->deathTimer - 3) * 2.0f / 3.0f) * 0.2333f)) * 0.01f);
    } else if (self->deathTimer < 17) {
        Actor_SetScale(&self->actor, ((((self->deathTimer - 8) * 2.0f / 3.0f) * 0.04f) + 0.8f) * 0.01f);
    } else {
        if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.002f)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EN_COMMON_WATER_MID);
            for (i = 0; i < 10; i++) {
                velocity.x = (Rand_ZeroOne() - 0.5f) * 7.0f;
                velocity.y = Rand_ZeroOne() * 7.0f;
                velocity.z = (Rand_ZeroOne() - 0.5f) * 7.0f;
                EffectSsDtBubble_SpawnCustomColor(play, &self->actor.world.pos, &velocity, &sBubbleAccel,
                                                  &sBubblePrimColor, &sBubbleEnvColor, FUN_001f7488(100, 50), 25,
                                                  false);
            }

            EnSyatekiOkuta_SetupDoNothing(self);
        }

        CopyF32(&self->actor.scale.y, &self->actor.scale.x);
        CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    }
}
#endif
}
