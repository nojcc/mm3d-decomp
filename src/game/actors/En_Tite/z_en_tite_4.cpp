/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c: func_80894BC8,
 * func_8089408C, func_808945EC and func_80895E28, with mm's D_80896B3C and D_80896B40. func_80894BC8 calls
 * func_8089484C (z_en_tite.cpp) and func_80893ED4 (z_en_tite_3.cpp) out of line, which those units would inline, so
 * these sit in a unit of their own. func_80893ADC is static: MM3D inlines it. MM3D inlines func_808945EC into
 * func_80895E28 and keeps its out-of-line copy. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and func_80894BC8, which loops object_tite_Anim_0012E4 once the animation func_80894B2C
 * (z_en_tite.cpp) plays ends, and goes on only while that loop plays (mm has neither).
 * The file's .data is all here (this unit holds it): sSphereInit, sDamageTable, sInitChain and the body part tables
 * (MM3D's skeleton has 10 limbs), with func_80893BCC's sAccel built on first use (Vec3fCtor) behind its guard;
 * EnTite_Init, EnTite_PostLimbDraw and func_80893BCC are its NON_MATCHING context. mm's D_80896B24 textures and
 * sTexturesDesegmented are not in MM3D.
 * func_80893F30, func_808945B4, func_80895D08, func_80895020, func_80895424, func_80894638 and func_80895AC0
 * (NON_MATCHING by one multiply's operand order) are mm's with their helpers inlined (static here: func_80893B10,
 * func_80893B70, func_80894414, func_8089595C, func_808955E4, func_80895CB0), and MM3D's: SkelAnime_Update is the
 * real one; Animation_OnFrame is FUN_0022dc60(.., 7.0f, 2.0f / 3); the walk sounds are 0x10004D7 and 0x100049D
 * (water); playSpeed is set with FUN_004f7144; func_80895020's timer is 38 (mm's 25) and it clears AC_ON before the
 * speed; func_80895424 raises yOffset by 400.0f * 2 / 3 below 2800 and sets it to 2800 above (mm only adds 400);
 * func_80895AC0 turns by 171 a frame (mm's 0x100) and func_80895CB0's Rand_S16Offset is FUN_001f7488. func_80895A10
 * is in z_en_tite_2.cpp: this unit's func_80895D08 calls it out of line. */
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

static ColliderSphereInit sSphereInit = {
    {
        COL_MATERIAL_HIT6,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_SPHERE,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x08 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_HARD,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 0, { { 0, 1500, 0 }, 20 }, 100 },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xF),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(0, 0x0),
    /* Fire arrow     */ DMG_ENTRY(2, 0x2),
    /* Ice arrow      */ DMG_ENTRY(1, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(0, 0x1),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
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

static CollisionCheckInfoInit sColChkInfoInit = { 2, 40, 40, MASS_HEAVY };

static Color_RGBA8 D_80896B3C = { 250, 250, 250, 255 };
static Color_RGBA8 D_80896B40 = { 180, 180, 180, 255 };
// Built by a constructor at start-up (Vec3fCtor; the file's static constructor, docs/compiler.md).
static Vec3fCtor D_80896B44(0.0f, 0.45f, 0.0f);

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_BLUE_TEKTITE, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 2000, ICHAIN_CONTINUE),
    ICHAIN_F32(terminalVelocity, -40, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -1000, ICHAIN_STOP),
};

static s8 sLimbToBodyParts1[OBJECT_TITE_LIMB_MAX] = {
    BODYPART_NONE,     ENTITE_BODYPART_0, BODYPART_NONE,     ENTITE_BODYPART_1, BODYPART_NONE,
    ENTITE_BODYPART_2, BODYPART_NONE,     ENTITE_BODYPART_3, BODYPART_NONE,     ENTITE_BODYPART_4,
};

static s8 sLimbToBodyParts2[OBJECT_TITE_LIMB_MAX] = {
    BODYPART_NONE,     ENTITE_BODYPART_0, ENTITE_BODYPART_5, ENTITE_BODYPART_1, ENTITE_BODYPART_6,
    ENTITE_BODYPART_2, ENTITE_BODYPART_7, ENTITE_BODYPART_3, ENTITE_BODYPART_8, ENTITE_BODYPART_4,
};

static s32 func_80893ADC(EnTite* self) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        return true;
    }
    return false;
}

void func_80894BC8(EnTite* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.speed, 0.0f, 1.0f, 0.5f, 0.0f);
    if (SkelAnime_Update(&self->skelAnime)) {
        Animation_MorphToLoop(&self->skelAnime, ENTITE_ANIM_0012E4, 4.0f);
    }
    if (func_80893ADC(self) && (self->actor.velocity.y <= 0.0f)) {
        self->actor.gravity = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.world.pos.y += self->actor.depthInWater - 1.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER2);
    } else {
        func_80893BCC(self, play);
    }

    if ((self->actor.speed == 0.0f) && ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || func_80893ADC(self)) &&
        (self->skelAnime.unk_3C.animation == ENTITE_ANIM_0012E4)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->collider.base.acFlags |= AC_ON;
        if ((Player_GetMask(play) == PLAYER_MASK_STONE) ||
            (((self->actor.xzDistToPlayer > 450.0f) || (self->actor.playerHeightRel > 80.0f)) &&
             (ABS_ALT(self->actor.shape.rot.x) < 4000) && (ABS_ALT(self->actor.shape.rot.z) < 4000))) {
            func_80893ED4(self);
        } else if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.playerHeightRel <= 80.0f) &&
                   Actor_IsFacingPlayer(&self->actor, 0x1770)) {
            func_80893A9C(self, play);
        } else {
            func_8089484C(self);
        }
    }
}

void func_8089408C(EnTite* self, PlayState* play) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_0004F8);
    if (!func_80893ADC(self)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    } else {
        self->actor.world.pos.y += self->actor.depthInWater;
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP_WATER);
    }

    if (self->actor.shape.yOffset < 0.0f) {
        s32 i;
        Vec3f sp70;
        Vec3f sp64;

        sp64.y = 3.0f;
        self->actor.shape.yOffset = 0.0f;

        for (i = 0; i < 4; i++) {
            sp64.x = 2.0f * Math_SinS(self->actor.shape.rot.y);
            sp64.z = 2.0f * Math_CosS(self->actor.shape.rot.y);
            sp70.x = self->actor.world.pos.x + (12.5f * sp64.x);
            sp70.y = self->actor.world.pos.y + 15.0f;
            sp70.z = self->actor.world.pos.z + (12.5f * sp64.z);
            func_800B0DE0(play, &sp70, &sp64, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);
            self->actor.shape.rot.y += 0x4000;
        }

        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.velocity.y = 10.0f;
    } else {
        self->actor.velocity.y = 8.0f;
    }

    self->actor.bgCheckFlags &=
        ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WATER | BGCHECKFLAG_WATER_TOUCH);
    self->actor.gravity = -1.0f;
    self->actor.speed = 4.0f;
    self->actionFunc = func_808942B4;
}

void func_808945EC(EnTite* self) {
    FUN_00512ba4(&self->skelAnime, ENTITE_ANIM_000A14);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actionFunc = func_80894638;
}

void func_80895E28(EnTite* self, PlayState* play) {
    Vec3f sp44;
    Vec3f sp38;
    s16 sp36;

    SkelAnime_Update(&self->skelAnime);
    self->actor.shape.rot.y += 0x1E00;

    sp44.x = self->actor.world.pos.x + Math_SinS(self->actor.shape.rot.y) * 25.0f;
    sp44.y = self->actor.world.pos.y + 15.0f;
    sp44.z = self->actor.world.pos.z + Math_CosS(self->actor.shape.rot.y) * 25.0f;

    sp36 = BINANG_SUB(self->actor.shape.rot.y, 0x4000);

    sp38.x = 2.0f * Math_SinS(sp36);
    sp38.y = 3.0f;
    sp38.z = 2.0f * Math_CosS(sp36);

    func_800B0DE0(play, &sp44, &sp38, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);

    sp44.x = (2.0f * self->actor.world.pos.x) - sp44.x;
    sp44.z = (2.0f * self->actor.world.pos.z) - sp44.z;
    sp38.x *= -1.0f;
    sp38.z *= -1.0f;

    func_800B0DE0(play, &sp44, &sp38, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);

    if (Math_StepToF(&self->actor.shape.yOffset, 0.0f, 200.0f)) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->collider.base.acFlags |= AC_ON;
        func_808945EC(self);
    }
}

#ifdef NON_MATCHING
// One extra vmov computing pos.x (armcc adds the random offset the other way round); data and the rest as the game.
void func_80893BCC(EnTite* self, PlayState* play) {
    static Vec3fCtor sAccel(0.0f, 0.3f, 0.0f);
    Vec3f pos;
    s32 i;
    s32 j;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        s32 surfaceMaterial = FUN_00237588(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);

        if ((surfaceMaterial == SURFACE_MATERIAL_DIRT) || (surfaceMaterial == SURFACE_MATERIAL_SAND)) {
            for (i = ENTITE_BODYPART_5; i < ENTITE_BODYPART_MAX; i++) {
                func_800BBFB0(play, &self->bodyPartsPos[i], 1.0f, 2, 80, 15, 1);
            }
        } else if (surfaceMaterial == SURFACE_MATERIAL_SNOW) {
            Vec3f* bodyPartPos;

            for (i = ENTITE_BODYPART_5; i < ENTITE_BODYPART_MAX; i++) {
                for (j = 0; j < 2; j++) {
                    bodyPartPos = &self->bodyPartsPos[i];
                    pos.x = bodyPartPos->x + Rand_CenteredFloat(1.0f);
                    pos.y = bodyPartPos->y + Rand_CenteredFloat(1.0f);
                    pos.z = bodyPartPos->z + Rand_CenteredFloat(1.0f);
                    func_800B0DE0(play, &pos, &gZeroVec3f, &sAccel, &D_80896B3C, &D_80896B40,
                                  (s32)Rand_ZeroFloat(16.0f) + 80, 15);
                }
            }
        }
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
    }
}
#endif

#ifdef NON_MATCHING
// MM3D's skeleton is set up from the object's archive (FUN_0046bf14) and, but for ENTITE_MINUS_2, its model's
// animation player is set to the object's animation 0, not looping, at speed 0 and frame 1 (structural: calls
// through the model). func_80895A10 and func_80893ED4 are inlined; mm's texture desegmenting is not in MM3D.
void EnTite_Init(Actor* thisx, PlayState* play) {
    EnTite* self = (EnTite*)thisx;
    ZARInfo* zarInfo;
    EnTiteAnimPlayer* animPlayer;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C, NULL,
                 self->jointTable, self->morphTable, OBJECT_TITE_LIMB_MAX);
    thisx->unk_020[0] |= 8;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 60.0f);
    Actor_SetFocus(&self->actor, 20.0f);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);
    Collider_InitAndSetSphere(play, &self->collider, &self->actor, &sSphereInit);
    self->collider.dim.worldSphere.radius = sSphereInit.dim.modelSphere.radius;
    self->updBgCheckInfoFlags =
        UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10;

    if (self->actor.params == ENTITE_MINUS_3) {
        self->actor.params = ENTITE_MINUS_2;
        self->unk_2BE = 240;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.shape.yOffset = -3000.0f;
        self->actor.shape.shadowDraw = NULL;
        func_80895A10(self);
    } else {
        if (self->actor.params == ENTITE_MINUS_4) {
            self->actor.params = ENTITE_MINUS_2;
            self->unk_2BE = 240;
        } else if (self->actor.params == ENTITE_MINUS_2) {
            self->unk_2BE = 128;
        } else {
            self->unk_2BE = 64;
        }
        func_80893ED4(self);
    }

    if (self->actor.params == ENTITE_MINUS_2) {
        self->updBgCheckInfoFlags |= UPDBGCHECKINFO_FLAG_40;
        self->actor.colChkInfo.health = 3;
    } else {
        animPlayer = ((EnTiteModel*)self->skelAnime.model)->animPlayer;
        animPlayer->vtbl->setAnimation(animPlayer, FUN_001f269c(zarInfo, 0));
        animPlayer = ((EnTiteModel*)self->skelAnime.model)->animPlayer;
        animPlayer->vtbl->setLoop(animPlayer, false);
        animPlayer = ((EnTiteModel*)self->skelAnime.model)->animPlayer;
        animPlayer->vtbl->setSpeed(animPlayer, 0.0f);
        animPlayer = ((EnTiteModel*)self->skelAnime.model)->animPlayer;
        animPlayer->vtbl->setFrame(animPlayer, 1.0f);
    }
}
#endif

#ifdef NON_MATCHING
// MM3D's: the limb's matrix comes as an argument; for unk_2BA < 0 the game rebuilds it inline from an identity
// matrix (a guarded static of a shared helper), the body part's position, Matrix_RotateZ by world.rot.z and the
// actor's scale, where mm draws the stored display list. Written here with FUN_0022ae28 for the rotation.
void EnTite_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* limbMtx, Actor* thisx) {
    EnTite* self = (EnTite*)thisx;
    s8 bodyPart1Index;

    if (self->unk_2BA == 0) {
        bodyPart1Index = sLimbToBodyParts1[limbIndex];
        if (bodyPart1Index != BODYPART_NONE) {
            Vec3f* pos = &self->bodyPartsPos[bodyPart1Index];

            pos->x = limbMtx->mf[0][3];
            pos->y = limbMtx->mf[1][3];
            pos->z = limbMtx->mf[2][3];
            if (bodyPart1Index >= ENTITE_BODYPART_1) {
                pos = &self->bodyPartsPos[ENTITE_BODYPART_4 + bodyPart1Index];
                pos->x = limbMtx->mf[0][3] + limbMtx->mf[0][0] * 2500.0f;
                pos->y = limbMtx->mf[1][3] + limbMtx->mf[1][0] * 2500.0f;
                pos->z = limbMtx->mf[2][3] + limbMtx->mf[2][0] * 2500.0f;
            }
        }
    } else if (self->unk_2BA > 0) {
        if (sLimbToBodyParts2[limbIndex] != BODYPART_NONE) {
            Vec3f* pos = &self->bodyPartsPos[sLimbToBodyParts2[limbIndex]];

            pos->x = limbMtx->mf[0][3];
            pos->y = limbMtx->mf[1][3];
            pos->z = limbMtx->mf[2][3];
        }

        if (limbIndex == OBJECT_TITE_LIMB_MAX - 1) {
            self->unk_2BA = -1;
        }
    } else if (sLimbToBodyParts2[limbIndex] != BODYPART_NONE) {
        s32 i;
        s32 j;

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                limbMtx->mf[i][j] = (i == j) ? 1.0f : 0.0f;
            }
        }
        limbMtx->mf[0][3] = self->bodyPartsPos[sLimbToBodyParts2[limbIndex]].x;
        limbMtx->mf[1][3] = self->bodyPartsPos[sLimbToBodyParts2[limbIndex]].y;
        limbMtx->mf[2][3] = self->bodyPartsPos[sLimbToBodyParts2[limbIndex]].z;
        if (self->actor.world.rot.z != 0) {
            FUN_0022ae28(limbMtx, MTXMODE_APPLY, BINANG_TO_RAD(self->actor.world.rot.z));
        }
        for (i = 0; i < 3; i++) {
            limbMtx->mf[i][0] *= self->actor.scale.x;
            limbMtx->mf[i][1] *= self->actor.scale.y;
            limbMtx->mf[i][2] *= self->actor.scale.z;
        }
    }
}
#endif

static s32 func_80893B10(EnTite* self) {
    Math_StepToF(&self->actor.velocity.y, 0.0f, 2.0f);
    return Math_StepToF(&self->actor.world.pos.y, (self->actor.world.pos.y + self->actor.depthInWater) - 1.0f, 2.0f);
}

static void func_80893B70(EnTite* self) {
    if (self->actor.params == ENTITE_MINUS_2) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->actor.gravity = 0.0f;
            func_80893B10(self);
        } else {
            self->actor.gravity = -1.0f;
        }
    }
}

static void func_80894414(EnTite* self) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_00069C);
    self->actionFunc = func_80894454;
}

void func_80893F30(EnTite* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    func_80893B70(self);
    if (self->unk_2BC > 0) {
        self->unk_2BC--;
    } else if ((Player_GetMask(play) != PLAYER_MASK_STONE) && (self->actor.xzDistToPlayer < 300.0f) &&
               (self->actor.playerHeightRel < 80.0f)) {
        func_808945EC(self);
    }
}

void func_808945B4(EnTite* self, PlayState* play) {
    if (func_80893B10(self)) {
        func_80894414(self);
    }
}

static void func_8089595C(EnTite* self, PlayState* play) {
    Vec3f sp2C;

    sp2C.x = Rand_CenteredFloat(20.0f) + self->actor.world.pos.x;
    sp2C.y = self->actor.world.pos.y + 15.0f;
    sp2C.z = Rand_CenteredFloat(20.0f) + self->actor.world.pos.z;
    func_800B0DE0(play, &sp2C, &gZeroVec3f, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);
}

void func_80895D08(EnTite* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 7.0f, 2.0f / 3)) {
        if (Rand_ZeroOne() < 0.5f) {
            func_8089595C(self, play);
        }
        Actor_PlaySfx(&self->actor, 0x10004D7);
    }
    if ((self->actor.xzDistToPlayer < 240.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        func_8089408C(self, play);
    } else {
        self->unk_2BC--;
        if (self->unk_2BC == 0) {
            func_80895A10(self);
        }
    }
}

void func_80895020(EnTite* self, PlayState* play) {
    Vec3f sp74;
    s32 i;
    f32 temp_f0;
    Vec3f* ptr;

    self->collider.base.acFlags &= ~AC_ON;
    self->actor.speed = 0.0f;
    self->actor.colorFilterTimer = 0;
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_TEKU_DEAD);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_2BA = 1;
    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, self->unk_2BE);
    self->unk_2BC = 38;
    self->actor.gravity = -0.58f;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;

    ptr = &self->unk_33C[0];
    for (i = 0; i < ENTITE_BODYPART_MAX; i++, ptr++) {
        Math_Vec3f_Diff(&self->bodyPartsPos[i], &self->actor.world.pos, &sp74);
        temp_f0 = Math3D_Vec3fMagnitude(&sp74);
        if (temp_f0 > 1.0f) {
            temp_f0 = 1.2f / temp_f0;
        }

        ptr->x = sp74.x * temp_f0;
        ptr->z = sp74.z * temp_f0;
        ptr->y = Rand_ZeroFloat(3.5f) + 5.5f;
    }
    self->actionFunc = func_808951B8;
}

static void func_808955E4(EnTite* self) {
    self->unk_2B9 = 0;
    self->actor.velocity.y = 13.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_LAST1_GROW_HEAD);
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_80895640;
}

void func_80895424(EnTite* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.z, -0x8000, 0xFA0);
    if (self->unk_2B8 != 0) {
        self->unk_2B8--;
    } else {
        self->unk_2B8 = Rand_ZeroOne() * 30.0f;
        self->skelAnime.unk_3C.curFrame = Rand_ZeroOne() * 5.0f;
    }

    SkelAnime_Update(&self->skelAnime);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->collider.base.acFlags |= AC_ON;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
            Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 20.0f, 11, 4.0f, 0, 0, false);
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        }

        if (self->unk_2BC == 0) {
            func_808955E4(self);
        } else {
            self->unk_2BC--;
        }
    } else if (self->actor.shape.yOffset < 2800.0f) {
        self->actor.shape.yOffset += 400.0f * 2 / 3;
    } else {
        self->actor.shape.yOffset = 2800.0f;
    }
}

#ifdef NON_MATCHING
// smulbb takes its operands the other way round (the game multiplies (temp_v0 >> 9) by unk_2BC with
// unk_2BC second); every other word matches.
static void func_80895CB0(EnTite* self) {
    FUN_004f7144(&self->skelAnime, 1.0f);
    self->actor.speed = 1.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->unk_2BC = FUN_001f7488(20, 20);
    self->actionFunc = func_80895D08;
}

void func_80895AC0(EnTite* self, PlayState* play) {
    s16 temp_v1;
    s32 temp_v0;

    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 7.0f, 2.0f / 3)) {
        if (Rand_ZeroOne() < 0.25f) {
            func_8089595C(self, play);
        }
        Actor_PlaySfx(&self->actor, 0x10004D7);
    }

    if ((self->unk_2BC == 1) || (self->unk_2BC == -1)) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            temp_v1 = self->actor.shape.rot.y - self->actor.wallYaw;
            temp_v0 = ABS_ALT(temp_v1);
            if (temp_v0 > 0x3000) {
                self->unk_2BC = (temp_v0 >> 9) * self->unk_2BC;
            }
        } else if (FUN_00503b04(&self->actor, &self->actor.home.pos) < 200.0f) {
            temp_v1 = self->actor.shape.rot.y - FUN_004e81c4(&self->actor, &self->actor.home.pos);
            temp_v0 = ABS_ALT(temp_v1);
            if (temp_v0 > 0x2000) {
                self->unk_2BC = (temp_v0 >> 9) * self->unk_2BC;
            }
        }
    }

    if ((self->actor.xzDistToPlayer < 240.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        func_8089408C(self, play);
    } else if (self->unk_2BC > 0) {
        self->unk_2BC--;
        self->actor.shape.rot.y += 171;
    } else if (self->unk_2BC < 0) {
        self->unk_2BC++;
        self->actor.shape.rot.y -= 171;
    } else {
        func_80895CB0(self);
    }
}
#endif

void func_80894638(EnTite* self, PlayState* play) {
    s16 temp_v0;
    s16 temp_v1;

    func_80893B70(self);
    temp_v0 = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
    if (temp_v0 > 0) {
        temp_v1 = (s32)(temp_v0 * (1.0f / 42.0f)) + 10;
    } else {
        temp_v1 = (s32)(temp_v0 * (1.0f / 42.0f)) - 10;
    }

    self->actor.shape.rot.y += temp_v1 * 2;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    FUN_004f7144(&self->skelAnime, temp_v1 * 0.01f);
    SkelAnime_Update(&self->skelAnime);

    if (FUN_0022dc60(&self->skelAnime, 7.0f, 2.0f / 3)) {
        if (func_80893ADC(self)) {
            Actor_PlaySfx(&self->actor, 0x100049D);
        } else {
            Actor_PlaySfx(&self->actor, 0x10004D7);
        }
    }

    if ((Player_GetMask(play) == PLAYER_MASK_STONE) || (self->actor.xzDistToPlayer > 450.0f) ||
        (self->actor.playerHeightRel > 80.0f)) {
        func_80893ED4(self);
    } else if (((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
                (func_80893ADC(self) && (self->actor.depthInWater < 10.0f))) &&
               Actor_IsFacingPlayer(&self->actor, 0xE38)) {
        if ((self->actor.xzDistToPlayer <= 180.0f) && (self->actor.playerHeightRel <= 80.0f)) {
            func_80893A9C(self, play);
        } else {
            func_8089484C(self);
        }
    }
}
}
