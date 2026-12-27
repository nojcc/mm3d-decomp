/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls
 * (FUN_004cfab0, FUN_004cfac0, FUN_00512ba4, FUN_004ab850 and FUN_004f7144), its scaled Rand_S16Offset (FUN_001f7488)
 * and its play speed, 1.5 where mm's is 1. func_80B2CF28 turns while unk_18E is past 13 and lunges at 13 where
 * mm's turns from 10 and lunges at 9, sets unk_18E back to 35 where mm's sets 0x17, and sets the play speed to 3
 * (FUN_004f7144) where mm's sets 2. func_80B2C9B8 bobs at 2/3 of mm's angle step per frame (unk_18D * 2.0f / 3.0f
 * * 0x800 where mm's has unk_18D * 0x800) and restarts unk_18D at 48 where mm's restarts it at 32.
 * func_80B2F37C (NON_MATCHING) draws MM3D's models: the lantern's light glow then model at modelMtx, or the soul
 * model at a copy of modelMtx turned to face the camera (an inlined three-row Y rotation, as EnPametfrog_Draw's). */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

static CollisionCheckInfoInit sColChkInfoInit = { 3, 25, 50, 50 };

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_POE, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 3200, ICHAIN_STOP),
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT3,
        AT_NONE,
        AC_NONE | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CBFFFE, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 20.0f, 40.0f, 20.0f, { 0.0f, 0.0f, 0.0f } },
};

static ColliderJntSphElementInit sJntSphElementsInit[1] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x00, 0x08 },
            { 0x00000000, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NORMAL,
            ACELEM_NONE,
            OCELEM_ON,
        },
        { POE_LIMB_LANTERN, { { 0.0f, 1400.0f, 0.0f }, 10.0f }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT3,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0xF),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xE),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(0, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, 0x0),
    /* Ice arrow      */ DMG_ENTRY(1, 0x0),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0x0),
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

// MM3D's 11 limbs (mm's 21).
static s8 sLimbToBodyParts[POE_LIMB_MAX] = {
    BODYPART_NONE,
    BODYPART_NONE,
    BODYPART_NONE,
    POE_BODYPART_TOP_CLOAK,
    POE_BODYPART_LEFT_UPPER_ARM,
    POE_BODYPART_LEFT_FOREARM,
    BODYPART_NONE,
    POE_BODYPART_RIGHT_FOREARM,
    POE_BODYPART_RIGHT_ARM_HAND,
    BODYPART_NONE,
    POE_BODYPART_BOTTOM_CLOAK,
};

static Vec3f D_80B2F734[] = {
    { -600.0f, 500.0f, 1700.0f },  // POE_BODYPART_7
    { -600.0f, 500.0f, -1700.0f }, // POE_BODYPART_8
    { 1000.0f, 1700.0f, 0.0f },    // POE_BODYPART_9
};

#ifdef NON_MATCHING
// About 38 words off. MM3D's Init: the skeleton (FUN_004e7848, animation 2); the lantern's model, whose material
// animation is set from the archive FUN_001f4fec returns (0x3271CC to 0x327244); the lantern sphere's radius is a float
// and its center copied through core registers. armcc loads the lantern's animation before the call to FUN_001f269c,
// the game after it, and keeps play and 0 in each other's registers.
// func_80B2D0E8 also sets the play speed and clears skelAnime.unk_89 in MM3D (0x327278, 0x32727C).
static inline void func_80B2D0E8(EnPoh* self) {
    self->unk_197 = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    FUN_00516e28(&self->skelAnime, (struct AnimationHeader*)1, 0.0f);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->actionFunc = func_80B2D140;
}

void EnPoh_Init(Actor* thisx, PlayState* play) {
    EnPoh* self = (EnPoh*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 30.0f);
    Collider_InitAndSetJntSph(play, &self->colliderSph, &self->actor, &sJntSphInit, self->colliderSphElements);
    self->colliderSph.elements[0].dim.worldSphere.radius = 0.0f;
    CopyF32(&self->colliderSph.elements[0].dim.worldSphere.center.x, &self->actor.world.pos.x);
    CopyF32(&self->colliderSph.elements[0].dim.worldSphere.center.y, &self->actor.world.pos.y);
    CopyF32(&self->colliderSph.elements[0].dim.worldSphere.center.z, &self->actor.world.pos.z);
    Collider_InitAndSetCylinder(play, &self->colliderCylinder, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);
    self->unk_18D = 48;
    self->unk_190 = FUN_001f7488(700, 300);
    self->lightNode = FUN_001e77c4(play, &play->lightCtx, &self->lightInfo);
    FUN_0032d59c(&self->lightInfo, self->actor.home.pos.x, self->actor.home.pos.y, self->actor.home.pos.z, 255, 255,
                 255, 0, 8);
    FUN_004e7848(&self->actor, play, &self->skelAnime, NULL, (struct AnimationHeader*)2, self->jointTable,
                 self->morphTable, POE_LIMB_MAX);
    self->lantern->materialAnim->SetAnim(
        FUN_001f269c(FUN_001f4fec(&self->actor, play, &self->model, 1, &self->lantern, 3, NULL), 1));
    self->lantern->materialAnim->SetLoop(true);
    self->lantern->materialAnim->SetSpeed(1.0f);
    self->actor.bgCheckFlags |= BGCHECKFLAG_PLAYER_400;
    func_80B2D0E8(self);
}
#endif

void EnPoh_Destroy(Actor* thisx, PlayState* play) {
    EnPoh* self = (EnPoh*)thisx;

    FUN_001f1090(play, &play->lightCtx, self->lightNode);
    Collider_DestroyJntSph(play, &self->colliderSph);
    Collider_DestroyCylinder(play, &self->colliderCylinder);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, &self->lantern, NULL);
}

static void func_80B2C910(Vec3f* vec, PlayState* play) {
    Camera* activeCam = GET_ACTIVE_CAM(play);
    Vec3f sp20;
    f32 temp_f0;

    if (activeCam != NULL) {
        Math_Vec3f_Diff(&activeCam->eye, &activeCam->at, &sp20);
        temp_f0 = Math3D_Vec3fMagnitude(&sp20);
        if (temp_f0 > 1.0f) {
            temp_f0 = 11.0f / temp_f0;
        } else {
            temp_f0 = 11.0f;
        }
        Math_Vec3f_ScaleAndStore(&sp20, temp_f0, vec);
    } else {
        Math_Vec3f_Copy(vec, &gZeroVec3f);
    }
}

#ifdef NON_MATCHING
// MM3D's 30 fps numbers (12/8/42/27/23 where mm's are 8/5/28/18/18, unk_18E * 2.0f / 3.0f in the angles, sizes and
// scale, 5.0f * 2.0f / 3.0f a frame), func_800B3030's extra argument (11) and one value stored to all three scale
// fields. func_80B2DC50 is static: MM3D inlines it. Not matched: the game keeps play in r9 and sp36 in r5, and
// copies unk_3D8's translation through core registers with the shadowDraw store after it.
static void func_80B2DC50(EnPoh* self, PlayState* play) {
    self->actor.update = func_80B2F328;
    self->actor.draw = func_80B2F37C;
    self->actor.shape.shadowDraw = NULL;
    CopyF32(&self->actor.world.pos.x, &self->unk_3D8.mf[0][3]);
    CopyF32(&self->actor.world.pos.y, &self->unk_3D8.mf[1][3]);
    CopyF32(&self->actor.world.pos.z, &self->unk_3D8.mf[2][3]);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actor.gravity = -1.0f;
    self->actor.shape.yOffset = 1500.0f;
    self->actor.world.pos.y -= 15.0f;
    self->actor.shape.rot.x = -0x8000;
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_MISC);
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
    self->actionFunc = func_80B2DD2C;
}

void func_80B2D300(EnPoh* self, PlayState* play) {
    static Vec3fCtor D_80B2F710(0.0f, 3.0f, 0.0f);
    Vec3f sp44;
    f32 sp40;
    s32 pad;
    s16 sp3A;
    s16 sp38;
    s16 sp36;

    self->unk_18E++;
    if (self->unk_18E < 12) {
        sp38 = Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x4800;
        if (self->unk_18E < 8) {
            sp3A = (self->unk_18E * 2.0f / 3.0f * 0x1000) - 0x4000;
            sp44.y = (Math_SinS(sp3A) * 23.0f) + (self->actor.world.pos.y + 40.0f);
            sp40 = Math_CosS(sp3A) * 23.0f;
            sp44.x = (sp40 * Math_SinS(sp38)) + self->actor.world.pos.x;
            sp44.z = (sp40 * Math_CosS(sp38)) + self->actor.world.pos.z;
        } else {
            sp44.y = self->actor.world.pos.y + 40.0f + (15.0f * (self->unk_18E * 2.0f / 3.0f - 5));
            sp44.x = (Math_SinS(sp38) * 23.0f) + self->actor.world.pos.x;
            sp44.z = (Math_CosS(sp38) * 23.0f) + self->actor.world.pos.z;
        }
        sp36 = (self->unk_18E * 2.0f / 3.0f * 10) + 80;
        func_800B3030(play, &sp44, &D_80B2F710, &gZeroVec3f, sp36, 0, 2, 11);
        sp44.x = (2.0f * self->actor.world.pos.x) - sp44.x;
        sp44.z = (2.0f * self->actor.world.pos.z) - sp44.z;
        func_800B3030(play, &sp44, &D_80B2F710, &gZeroVec3f, sp36, 0, 2, 11);
        CopyF32(&sp44.x, &self->actor.world.pos.x);
        CopyF32(&sp44.z, &self->actor.world.pos.z);
        func_800B3030(play, &sp44, &D_80B2F710, &gZeroVec3f, sp36, 0, 2, 11);
    } else if (self->unk_18E == 42) {
        func_80B2DC50(self, play);
    } else if (self->unk_18E > 27) {
        self->actor.scale.z = self->actor.scale.y = self->actor.scale.x = (42 - self->unk_18E) * 2.0f / 3.0f * 0.001f;
        self->actor.world.pos.y += 5.0f * 2.0f / 3.0f;
    }

    if (self->unk_18E < 23) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
    }

    if (self->unk_18E == 27) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_DISAPPEAR);
    }
}
#endif

#ifdef NON_MATCHING
// MM3D's PostLimbDraw takes the limb's matrix (mtx) where mm's uses the matrix stack: Matrix_Scale, Matrix_Get,
// Matrix_MultZero, Matrix_MultVecX/Y and Matrix_MultVec3f are written on it. It has no display list to add (mm's
// gPoeBurnDL), scales the lantern from unk_18E 28 (mm's 19), and passes the light's position as floats. Not matched.
void EnPoh_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    s32 bodyPartIndex;
    Vec3f sp60;
    EnPoh* self = (EnPoh*)thisx;
    f32 scale;
    s32 i;
    s32 j;

    Collider_UpdateSpheres(limbIndex, &self->colliderSph, mtx);

    if (limbIndex == POE_LIMB_LANTERN) {
        if ((self->actionFunc == func_80B2D300) && (self->unk_18E >= 28) && (self->actor.scale.x != 0.0f)) {
            scale = 0.01f / self->actor.scale.x;
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    mtx->mf[i][j] *= scale;
                }
            }
        }
        FUN_001fe8a0(&self->unk_3D8, mtx);
        func_80B2C910(&sp60, play);
        FUN_0032d59c(&self->lightInfo, self->colliderSph.elements[0].dim.worldSphere.center.x + sp60.x,
                     self->colliderSph.elements[0].dim.worldSphere.center.y + sp60.y,
                     self->colliderSph.elements[0].dim.worldSphere.center.z + sp60.z, self->unk_198, self->unk_199,
                     self->unk_19A, self->unk_19B * (200.0f / 255.0f), 8);
    }

    bodyPartIndex = sLimbToBodyParts[limbIndex];
    if (bodyPartIndex != BODYPART_NONE) {
        if (bodyPartIndex <= POE_BODYPART_RIGHT_FOREARM) {
            CopyF32(&self->bodyPartsPos[bodyPartIndex].x, &mtx->mf[0][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].y, &mtx->mf[1][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].z, &mtx->mf[2][3]);
        } else if (bodyPartIndex == POE_BODYPART_BOTTOM_CLOAK) {
            self->bodyPartsPos[bodyPartIndex].x = mtx->mf[0][3] + mtx->mf[0][0] * 2000.0f;
            self->bodyPartsPos[bodyPartIndex].y = mtx->mf[1][3] + mtx->mf[1][0] * 2000.0f;
            self->bodyPartsPos[bodyPartIndex].z = mtx->mf[2][3] + mtx->mf[2][0] * 2000.0f;
        } else {
            Vec3f* vec = &self->bodyPartsPos[bodyPartIndex + 2];
            Vec3f* vec2 = &D_80B2F734[0];

            self->bodyPartsPos[bodyPartIndex].x = mtx->mf[0][3] + mtx->mf[0][0] * -2000.0f;
            self->bodyPartsPos[bodyPartIndex].y = mtx->mf[1][3] + mtx->mf[1][0] * -2000.0f;
            self->bodyPartsPos[bodyPartIndex].z = mtx->mf[2][3] + mtx->mf[2][0] * -2000.0f;
            self->bodyPartsPos[bodyPartIndex + 1].x = mtx->mf[0][3] + mtx->mf[0][1] * -2000.0f;
            self->bodyPartsPos[bodyPartIndex + 1].y = mtx->mf[1][3] + mtx->mf[1][1] * -2000.0f;
            self->bodyPartsPos[bodyPartIndex + 1].z = mtx->mf[2][3] + mtx->mf[2][1] * -2000.0f;

            for (i = bodyPartIndex + 2; i < POE_BODYPART_MAX; i++, vec++, vec2++) {
                FUN_00224540(vec, mtx, vec2);
            }
        }
    }
}
#endif

static void func_80B2E0B0(EnPoh* self) {
    Lights_PointNoGlowSetInfo(&self->lightInfo, self->actor.world.pos.x, self->actor.world.pos.y,
                              self->actor.world.pos.z, 0, 0, 0, 0, 8);
    self->actor.shape.yOffset = 0.0f;
    self->unk_190 = 0;
    self->actor.shape.rot.y = 0;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->unk_194 = 0;
    self->unk_197 = 0;
    self->unk_195 = 0;
    self->unk_196 = 200;
    CopyF32(&self->actor.home.pos.y, &self->actor.world.pos.y);
    self->actor.scale.x = 0.0f;
    self->actor.scale.y = 0.0f;
    self->actor.shape.rot.x = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EV_METAL_BOX_BOUND);
    self->actionFunc = func_80B2E180;
}

void func_80B2DD2C(EnPoh* self, PlayState* play) {
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight <= BGCHECK_Y_MIN)) {
        EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 6.0f, 0, 1, 1, 15, OBJECT_PO, 10, 1);
        func_80B2E0B0(self);
    }

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 10.0f, 10.0f, UPDBGCHECKINFO_FLAG_4);
}

#ifdef NON_MATCHING
// func_80B2CD64: near miss, 2 off: the speed's 0.0f in the inlined func_80B2CEC8 is made in s1 where the game uses
// s0.
static void func_80B2CEC8(EnPoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)3, -6.0f);
    self->skelAnime.unk_3C.playSpeed = 1.5f;
    self->skelAnime.unk_89 = 1;
    self->unk_18E = 18;
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
    self->actionFunc = func_80B2CF28;
}

void func_80B2CD64(EnPoh* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    if (self->unk_18E != 0) {
        self->unk_18E--;
    }

    yawDiff = self->actor.yawTowardsPlayer - player->actor.shape.rot.y;
    if (yawDiff > 0x3000) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer + 0x3000, 0x71C);
    } else if (yawDiff < -0x3000) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer - 0x3000, 0x71C);
    } else {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x71C);
    }

    func_80B2C9B8(self, play);

    if (self->actor.xzDistToPlayer > 280.0f) {
        func_80B2CB60(self);
    } else if ((self->unk_18E == 0) && (self->actor.xzDistToPlayer < 140.0f) &&
               !Player_IsFacingActor(&self->actor, 0x2AAA, play)) {
        func_80B2CEC8(self);
    }

    if (self->unk_197 == 255) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    }
}
#endif

#ifdef NON_MATCHING
// Inlined in the game: func_80B2D6EC (z_en_poh_2.cpp) and func_80B2CBBC call it.
static void func_80B2CD14(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 2);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->actionFunc = func_80B2CD64;
    self->unk_18E = 0;
    self->actor.speed = 2.0f;
}
#endif

#ifdef NON_MATCHING
// func_80B2CBBC: near miss, 3 words short and 42 off: the game reaches the skeleton through a hoisted base
// (self + 0x234) for the play speed and frame checks, and makes a fresh zero for each store of the inlined
// func_80B2CD14, func_80B2D694 and func_80B2CA4C.
static void func_80B2CA4C(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 0);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->unk_18E = FUN_001f7488(2, 3);
    self->actionFunc = func_80B2CAA4;
    self->actor.speed = 0.0f;
}

static void func_80B2D694(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 0);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->unk_192 = BINANG_ROT180(self->actor.world.rot.y);
    self->actionFunc = func_80B2D6EC;
    self->actor.speed = 0.0f;
}

void func_80B2CBBC(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.speed, 1.0f, 0.2f);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) && (self->unk_18E != 0)) {
        self->unk_18E--;
    }

    if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 400.0f) {
        self->unk_192 = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    }

    Math_ScaledStepToS(&self->actor.world.rot.y, self->unk_192, 0x71C);
    func_80B2C9B8(self, play);
    if ((self->actor.xzDistToPlayer < 200.0f) && (self->unk_18E < 29)) {
        func_80B2CD14(self);
    } else if (self->unk_18E == 0) {
        if (Rand_ZeroOne() < 0.1f) {
            func_80B2D694(self);
        } else {
            func_80B2CA4C(self);
        }
    }

    if (self->unk_197 == 255) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    }
}
#endif

#ifdef NON_MATCHING
// 2 words short: the game reads the play speed as a float through &skelAnime (add, vldr, vmov) where this loads its
// bits with one ldr.
void func_80B2D140(EnPoh* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_197 = 255;
        self->unk_190 = FUN_001f7488(700, 300);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        func_80B2CB60(self);
    } else if (FUN_004ab850(&self->skelAnime) > 10.0f) {
        self->unk_197 = (FUN_004ab850(&self->skelAnime) - 10.0f) * 0.05f * 255.0f;
    }

    if ((self->skelAnime.unk_3C.playSpeed < 0.5f) && (self->actor.xzDistToPlayer < 280.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKIDS_APPEAR);
        FUN_004f7144(&self->skelAnime, 1.5f);
    }
}
#endif

#ifdef NON_MATCHING
// 17 words off: the 0 that clears skelAnime.unk_89 and unk_18E is kept in r6 across both branches where the game sets
// r1 to 0 in each. MM3D clears unk_18E first in func_80B2D2C0, and resets the play speed to 1 and skelAnime.unk_89 as
// it flees, for 300 frames (mm's 200).
static void func_80B2D2C0(EnPoh* self) {
    self->unk_18E = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80B2D300;
}

static void func_80B2DAD0(EnPoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -5.0f);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->actor.speed = 5.0f;
    self->actor.world.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
    self->colliderCylinder.base.acFlags |= AC_ON;
    self->unk_18E = 300;
    self->actionFunc = func_80B2DB44;
}

void func_80B2D07C(EnPoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health != 0) {
            func_80B2DAD0(self);
        } else {
            func_80B2D2C0(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 16 words off, one word short: the game sets r1 to 0 and copies it to r0 for skelAnime.unk_89 and unk_18E, as in
// func_80B2D2C0, where this sets r0 once. MM3D's func_80B2CD14 resets the play speed and skelAnime.unk_89.
void func_80B2CAA4(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) && (self->unk_18E != 0)) {
        self->unk_18E--;
    }

    func_80B2C9B8(self, play);

    if (self->actor.xzDistToPlayer < 200.0f) {
        func_80B2CD14(self);
    } else if (self->unk_18E == 0) {
        func_80B2CB60(self);
    }

    if (self->unk_197 == 255) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_FLY);
    }
}
#endif
void func_80B2D7D4(EnPoh* self, PlayState* play) {
    if (self->unk_18C != 0) {
        self->unk_18C--;
    }

    self->actor.world.rot.y +=
        (self->unk_192 > 0) ? (s32)(self->unk_192 * 2.0f / 3.0f + 0.5f) : (s32)(self->unk_192 * 2.0f / 3.0f - 0.5f);

    if (self->unk_18C < 24) {
        Math_ScaledStepToS(&self->unk_192, 0, 0x200);
    }

    func_80B2C9B8(self, play);
    self->unk_197 = self->unk_18C * (255.0f / 48.0f);
    if (self->unk_18C == 0) {
        self->unk_190 = FUN_001f7488(100, 50);
        self->colliderCylinder.elem.acDmgInfo.dmgFlags = 0x40001;
        func_80B2CB60(self);
    }
}

#ifdef NON_MATCHING
// 4 words off: the same rounded step as func_80B2D7D4; with the int cast the float registers of the rounding swap.
void func_80B2D980(EnPoh* self, PlayState* play) {
    self->unk_18C++;
    self->actor.world.rot.y -=
        (s32)((self->unk_192 > 0) ? (self->unk_192 * 2.0f / 3.0f + 0.5f) : (self->unk_192 * 2.0f / 3.0f - 0.5f));
    if (self->unk_18C >= 24) {
        Math_ScaledStepToS(&self->unk_192, 0, 0x200);
    }

    func_80B2C9B8(self, play);
    self->unk_197 = self->unk_18C * (255.0f / 48.0f);
    if (self->unk_18C == 48) {
        self->unk_190 = FUN_001f7488(700, 300);
        self->unk_18C = 0;
        self->colliderCylinder.elem.acDmgInfo.dmgFlags = ~0x8340001;
        func_80B2CB60(self);
    }
}
#endif

void func_80B2DB44(EnPoh* self, PlayState* play) {
    f32 sp24;

    FUN_004cfab0(&self->skelAnime);
    sp24 = Math_SinS(self->unk_18D * 0x800) * 3.0f;
    self->actor.world.pos.x -= sp24 * Math_CosS(self->actor.shape.rot.y);
    self->actor.world.pos.z += sp24 * Math_SinS(self->actor.shape.rot.y);
    Math_ScaledStepToS(&self->actor.world.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 0x71C);
    func_80B2C9B8(self, play);
    self->unk_18E--;
    if ((self->unk_18E == 0) || (self->actor.xzDistToPlayer > 250.0f)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        func_80B2CB60(self);
    }
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PO_AWAY);
}

void func_80B2CF28(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PO_KANTERA);
        if (self->unk_18E != 0) {
            self->unk_18E--;
        }
    }

    func_80B2C9B8(self, play);
    if (self->unk_18E > 13) {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xAAA);
    } else if (self->unk_18E == 13) {
        self->actor.speed = 5.0f;
        FUN_004f7144(&self->skelAnime, 3.0f);
    } else if (self->unk_18E == 0) {
        func_80B2CB60(self);
        self->unk_18E = 35;
    }
}

void func_80B2C9B8(EnPoh* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_StepToF(&self->actor.world.pos.y, player->actor.world.pos.y, 1.0f);
    self->actor.world.pos.y += 2.5f * Math_SinS(self->unk_18D * 2.0f / 3.0f * 0x800);
    if (self->unk_18D != 0) {
        self->unk_18D--;
    }

    if (!self->unk_18D) {
        self->unk_18D = 48;
    }
}
void func_80B2D628(EnPoh* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        func_80B2CB60(self);
        self->unk_18E = 35;
    } else {
        Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
        self->actor.shape.rot.y += 0xAAB;
    }
}

static void func_80B2E1D8(EnPoh* self) {
    CopyF32(&self->actor.home.pos.y, &self->actor.world.pos.y);
    Actor_SetFocus(&self->actor, -10.0f);
    self->unk_18E = 300;
    self->unk_18D = 48;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80B2E230;
}

void func_80B2E180(EnPoh* self, PlayState* play) {
    self->actor.home.pos.y += 2.0f * 2.0f / 3.0f;
    EnBigpo_AdjustPoAlpha(self, 20);
    if (self->unk_197 == 255) {
        func_80B2E1D8(self);
    }
}

static void func_80B2E3B0(EnPoh* self) {
    AudioSfx_StopByPosAndId(&self->actor.world.pos, NA_SE_EN_PO_BIG_CRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_PO_LAUGH);
    self->actionFunc = FUN_00380010;
}

void func_80B2E230(EnPoh* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->unk_18E--;
    if (self->unk_18E == 0) {
        func_80B2E3B0(self);
        return;
    }

    Actor_OfferGetItem(&self->actor, play, GI_MAX, 35.0f, 60.0f);
    self->actor.world.pos.y = (Math_SinS(self->unk_18D * 2.0f / 3.0f * 0x800) * 5.0f) + self->actor.home.pos.y;
    if (self->unk_18D) {
        self->unk_18D--;
    }

    if (self->unk_18D == 0) {
        self->unk_18D = 48;
    }

    Actor_SetFocus(&self->actor, -10.0f);
    Lights_PointNoGlowSetInfo(&self->lightInfo, self->actor.world.pos.x, self->actor.world.pos.y,
                              self->actor.world.pos.z, 100, 0, 150, self->unk_197 * (40.0f / 51.0f), 8);
}

static void func_80B2E8E0(EnPoh* self) {
    if ((self->actionFunc == func_80B2D140) && (FUN_004ab850(&self->skelAnime) < 12.0f)) {
        self->unk_198 = self->unk_199 = self->unk_19A = (FUN_004ab850(&self->skelAnime) * 16.66f) + 55.0f;
        self->unk_19B = FUN_004ab850(&self->skelAnime) * 16.666666f;
    } else {
        f32 rand = Rand_ZeroOne();

        self->unk_198 = (s32)(rand * 30.0f) + 225;
        self->unk_199 = (s32)(rand * 100.0f) + 155;
        self->unk_19A = (s32)(rand * 160.0f) + 95;
        self->unk_19B = 200;
    }
}

void func_80B2F328(Actor* thisx, PlayState* play) {
    EnPoh* self = (EnPoh*)thisx;

    self->actionFunc(self, play);
    if (self->actionFunc != func_80B2DD2C) {
        self->unk_190++;
    }

    func_80B2E8E0(self);
}

#ifdef NON_MATCHING
// 30 words off: the game puts sp7C at sp+0x14 and the inlined func_80B2C910's Vec3f at sp+0x20, sharing it with the
// matrix; ours puts them 8 bytes lower, and keeps the active camera in r3 where the game reuses r0.
void func_80B2F37C(Actor* thisx, PlayState* play) {
    EnPoh* self = (EnPoh*)thisx;
    Vec3f sp7C;

    if (self->actionFunc == func_80B2DD2C) {
        func_80B2C910(&sp7C, play);
        FUN_0032d59c(&self->lightInfo, self->actor.world.pos.x + sp7C.x, self->actor.world.pos.y + sp7C.y,
                     self->actor.world.pos.z + sp7C.z, self->unk_198, self->unk_199, self->unk_19A, 200, 8);
        FUN_001fe898(self->model, &self->actor.modelMtx);
        FUN_0020a898(self->model, 0);
    } else {
        MtxF mtx;
        f32 angle;
        f32 sin;
        f32 cos;
        f32 temp;
        s32 i;

        FUN_001fe8a0(&mtx, &self->actor.modelMtx);
        angle = BINANG_TO_RAD(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000);
        if (angle != 0.0f) {
            sin = sinf(angle);
            cos = cosf(angle);
            for (i = 0; i < 3; i++) {
                temp = mtx.mf[i][0];
                mtx.mf[i][0] = (temp * cos) - (mtx.mf[i][2] * sin);
                mtx.mf[i][2] = (temp * sin) + (mtx.mf[i][2] * cos);
            }
        }
        FUN_001fe898(self->lantern, &mtx);
        FUN_0020a898(self->lantern, 1);
    }
}
#endif
}
