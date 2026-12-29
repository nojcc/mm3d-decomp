/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Am/z_en_am.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D changes:
 * - func_808B0640's timer is 60 (40 in mm). func_808B0358, which MM3D calls out of line from func_808B066C, is in
 *   z_en_am_2.cpp, with the functions that inline it (EnAm_ApplyEnemyTexture, func_808B07A8, func_808B0B4C).
 * - EnAm_RemoveEnemyTexture steps textureBlend by 7 (10 in mm); the inlined EnAm_WakeUp sets returnHomeTimer to 450
 *   (300 in mm).
 * - func_808B0208 replaces Animation_OnFrame with FUN_0022dc60(skelAnime, 8.0f, 2.0f / 3), reads curFrame through
 *   FUN_004d19ec, and gives the hop a velocity of 8 (12 in mm). The inlined EnAm_SpawnEffects builds its velocity and
 *   accel on first use (function-local statics with a constructor).
 * - func_808B057C's hop speed is 4 (6 in mm) and its explodeTimer 2 (1 in mm). Actor_WorldYawTowardPoint and
 *   Actor_WorldDistXZToPoint are FUN_004e81c4 and FUN_00503b04.
 * - func_808B0894 spawns its bomb with MM3D's last Actor_Spawn argument 1, and its flashing colour filter is 160 for
 *   6 frames (255 for 4 in mm).
 * - EnAm_PostLimbDraw is MM3D's: limbs 2, 1, 4 and 3 (mm's 4, 0xD, 7 and 0xA), and the points are transformed by a
 *   matrix the caller passes (FUN_00224540) where mm uses Matrix_MultVec3f.
 * - EnAm_Init (NON_MATCHING) sets up MM3D's second model and skeleton; see the comment there.
 * EnAm_Destroy, EnAm_TakeDamage, EnAm_UpdateDamage, func_808B0AD0, EnAm_Update and EnAm_Draw are not ported here.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Am/z_en_am.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

static ColliderCylinderInit sEnemyCylinderInit = {
    {
        COL_MATERIAL_HIT5,
        AT_NONE | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x08 },
        { 0x81C2C788, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 23, 98, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_METAL,
        AT_NONE,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x760D3877, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 23, 98, 0, { 0, 0, 0 } },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0xF),
    /* Deku Stick     */ DMG_ENTRY(0, 0xF),
    /* Horse trample  */ DMG_ENTRY(0, 0xF),
    /* Explosives     */ DMG_ENTRY(1, 0xF),
    /* Zora boomerang */ DMG_ENTRY(0, 0xF),
    /* Normal arrow   */ DMG_ENTRY(0, 0xF),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xD),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(0, 0xF),
    /* Ice arrow      */ DMG_ENTRY(0, 0xF),
    /* Light arrow    */ DMG_ENTRY(0, 0xF),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(0, 0xF),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0xF),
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
    /* Powder Keg     */ DMG_ENTRY(1, 0xF),
};

static CollisionCheckInfoInit sColChkInfoInit = { 1, 23, 98, MASS_HEAVY };

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 14, ICHAIN_CONTINUE),
    ICHAIN_S8(hintId, TATL_HINT_ID_ARMOS, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -4000, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 2000, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// MM3D allocates a second model (operator new, 0x1DF978, with its constructor 0x1D7194) into model2 and sets up a
// second skeleton on it (skelAnime2) from the object's archive, and inlines func_808AFF9C; the allocation is not
// written here.
void EnAm_Init(Actor* thisx, PlayState* play) {
    EnAm* self = (EnAm*)thisx;
    ZARInfo* zarInfo;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 300.0f / 7.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 ARMOS_ANIM_PUSHED_BACK, self->jointTable, self->morphTable, OBJECT_AM_LIMB_MAX);
    FUN_0046bf14(zarInfo, play, &self->skelAnime2, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), self->model2,
                 ARMOS_ANIM_PUSHED_BACK, self->jointTable2, self->morphTable2, OBJECT_AM_LIMB_MAX);
    Collider_InitAndSetCylinder(play, &self->enemyCollider, &self->actor, &sEnemyCylinderInit);
    Collider_InitAndSetCylinder(play, &self->interactCollider, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);
    self->actor.home.pos.x -= 9.0f * Math_SinS(self->actor.shape.rot.y);
    self->actor.home.pos.z -= 9.0f * Math_CosS(self->actor.shape.rot.y);
    self->actor.world.pos.x = self->actor.home.pos.x;
    self->actor.world.pos.z = self->actor.home.pos.z;
    func_808AFF9C(self);
}
#endif

#ifdef NON_MATCHING
// func_808B0208: armcc forms self + 0x700 early where the game leaves a NOP (0x2BD758). The current frame
// is set with SkelAnime_SetCurFrame, whose store takes the place of its call (0x2BD7D4).
static void EnAm_SpawnEffects(EnAm* self, PlayState* play) {
    static Vec3fCtor sVelocity(0.0f, -1.5f, 0.0f);
    static Vec3fCtor sAccel(0.0f, -(1.0f / 5.0f), 0.0f);
    static Color_RGBA8 sPrimColor = { 100, 100, 100, 0 };
    static Color_RGBA8 sEnvColor = { 40, 40, 40, 0 };
    s32 i;
    Vec3f effectPos;
    s32 pad;

    // Dust Clouds that spawn from the hop
    for (i = 4; i > 0; i--) {
        effectPos.x = Rand_CenteredFloat(65.0f) + self->actor.world.pos.x;
        effectPos.y = Rand_CenteredFloat(10.0f) + (self->actor.world.pos.y + 40.0f);
        effectPos.z = Rand_CenteredFloat(65.0f) + self->actor.world.pos.z;
        EffectSsKirakira_SpawnSmall(play, &effectPos, &sVelocity, &sAccel, &sPrimColor, &sEnvColor);
    }
    Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_WALK);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 4.0f, 3, 8.0f, 300, 15, false);
}

void func_808B0208(EnAm* self, PlayState* play) {
    // If the armos is against a wall, rotate and turn away from it
    if ((self->actor.speed > 0.0f) && (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        self->actor.world.rot.y = (self->actor.wallYaw * 2) - self->actor.world.rot.y;
        self->actor.world.pos.x += self->actor.speed * Math_SinS(self->actor.world.rot.y);
        self->actor.world.pos.z += self->actor.speed * Math_CosS(self->actor.world.rot.y);
    }
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3)) {
        self->actor.velocity.y = 8.0f;
        CopyF32(&self->actor.speed, &self->speed);
    } else if (FUN_004d19ec(&self->skelAnime) > 11.0f) {
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            SkelAnime_SetCurFrame(&self->skelAnime, 11.0f);
        } else {
            Math_ScaledStepToS(&self->actor.world.rot.y, self->armosYaw, 0x1F40);
            self->actor.speed = 0.0f;
            if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
                EnAm_SpawnEffects(self, play);
            }
        }
    }
    if (self->actionFunc != func_808B0894) {
        self->actor.shape.rot.y = self->actor.world.rot.y;
    }
}
#endif

static void EnAm_WakeUp(EnAm* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_WAVE);
    Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_VOICE);
    self->returnHomeTimer = 450;
    self->actionFunc = EnAm_ApplyEnemyTexture;
}

void EnAm_RemoveEnemyTexture(EnAm* self, PlayState* play) {
    if (((self->enemyCollider.base.ocFlags1 & OC1_HIT) && (self->enemyCollider.base.ocFlags2 & OC2_HIT_PLAYER)) ||
        (self->interactCollider.base.acFlags & AC_HIT)) {
        if (self->textureBlend == 0) {
            EnAm_WakeUp(self);
        }
    } else if (self->textureBlend > 7) {
        self->textureBlend -= 7;
    } else {
        self->textureBlend = 0;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->unkFlag = 0;
    }
}

void func_808B0508(EnAm* self, PlayState* play) {
    func_808B0208(self, play);
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        Math_StepToF(&self->actor.world.pos.x, self->actor.home.pos.x, 2.0f);
        Math_StepToF(&self->actor.world.pos.z, self->actor.home.pos.z, 2.0f);
    }
    if (self->actor.home.rot.y == self->actor.world.rot.y) {
        func_808AFF9C(self);
    }
}

void func_808B066C(EnAm* self, PlayState* play) {
    if (self->explodeTimer != 0) {
        self->explodeTimer--;
    } else {
        self->armosYaw = self->actor.yawTowardsPlayer;
        func_808B0208(self, play);
        if (self->armosYaw == self->actor.shape.rot.y) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_AMOS_VOICE);
            func_808B0358(self);
        }
    }
}
static void func_808B0640(EnAm* self) {
    self->explodeTimer = 60;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 0.0f;
    self->actionFunc = func_808B066C;
}

static void func_808B0460(EnAm* self) {
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 0.0f;
    self->armosYaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actionFunc = func_808B04A8;
}

void func_808B03C0(EnAm* self, PlayState* play) {
    self->armosYaw = self->actor.yawTowardsPlayer;
    func_808B0208(self, play);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->explodeTimer--;
    }
    if (self->explodeTimer == 0) {
        func_808B0640(self);
    } else if ((self->returnHomeTimer == 0) || FUN_00503b04(&self->actor, &self->actor.home.pos) > 240.0f) {
        func_808B0460(self);
    }
}

static void func_808B04E4(EnAm* self) {
    self->speed = 0.0f;
    self->armosYaw = self->actor.home.rot.y;
    self->actionFunc = func_808B0508;
}

static void func_808B057C(EnAm* self) {
    self->speed = 4.0f;
    self->armosYaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->explodeTimer = 2;
    self->actionFunc = func_808B05C8;
}

void func_808B04A8(EnAm* self, PlayState* play) {
    func_808B0208(self, play);
    if (self->armosYaw == self->actor.world.rot.y) {
        func_808B057C(self);
    }
}

void func_808B05C8(EnAm* self, PlayState* play) {
    self->armosYaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    func_808B0208(self, play);
    if (FUN_00503b04(&self->actor, &self->actor.home.pos) < 8.0f) {
        func_808B04E4(self);
    }
}

#ifdef NON_MATCHING
// Register allocation: the game keeps 0 in a register for Math_SinS(0)/Math_CosS(0) and the spawn arguments and
// reloads play from the stack.
void func_808B0894(EnAm* self, PlayState* play) {
    static Color_RGBA8 sPrimColor = { 150, 150, 150, 255 };
    static Color_RGBA8 sEnvColor = { 100, 100, 100, 150 };
    s32 i;
    Vec3f dustPos;
    s32 pad;

    self->explodeTimer--;
    self->armosYaw = self->actor.yawTowardsPlayer;
    func_808B0208(self, play);
    if (self->explodeTimer == 1) {
        EnBom* bomb =
            (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x, self->actor.world.pos.y,
                                self->actor.world.pos.z, BOMB_EXPLOSIVE_TYPE_BOMB, 0, 2, BOMB_TYPE_BODY, 1);
        if (bomb != NULL) {
            bomb->timer = 0;
        }
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_DEAD);
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0xB0);

        for (i = 0; i < 8; i++) {
            dustPos.x = (Math_SinS(0) * 7.0f) + self->actor.world.pos.x;
            dustPos.y = (Rand_CenteredFloat(10.0f) * 6.0f) + (self->actor.world.pos.y + 40.0f);
            dustPos.z = (Math_CosS(0) * 7.0f) + self->actor.world.pos.z;

            func_800B0EB0(play, &dustPos, &gZeroVec3f, &gZeroVec3f, &sPrimColor, &sEnvColor, 200, 45, 12);
        }
    } else if (self->explodeTimer == 0) {
        Actor_Kill(&self->actor);
        return;
    } else if (!(self->explodeTimer & 3)) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 6);
    }
    if (self->actor.world.rot.z < 0x1F40) {
        self->actor.world.rot.z += 0x320;
    }
    self->actor.shape.rot.y += self->actor.world.rot.z;
}
#endif

static Vec3f D_808B1128[] = {
    { 4700.0f, -500.0f, 1800.0f },  // ENAM_BODYPART_0
    { 4700.0f, -500.0f, -1800.0f }, // ENAM_BODYPART_1
    { 2000.0f, -1500.0f, 0.0f },    // ENAM_BODYPART_2
    { 2000.0f, 0.0f, -1500.0f },    // ENAM_BODYPART_3
    { 2000.0f, 0.0f, 1500.0f },     // ENAM_BODYPART_4
};

static Vec3f D_808B1164[] = {
    { 0.0f, -3000.0f, 0.0f },  // ENAM_BODYPART_5, ENAM_BODYPART_7
    { 700.0f, -800.0f, 0.0f }, // ENAM_BODYPART_6, ENAM_BODYPART_8
};

static Vec3f D_808B117C[] = {
    { 800.0f, 1000.0f, -1000.0f },  // ENAM_BODYPART_9
    { 800.0f, 1000.0f, 1000.0f },   // ENAM_BODYPART_10
    { 800.0f, -1000.0f, 1000.0f },  // ENAM_BODYPART_11
    { 800.0f, -1000.0f, -1000.0f }, // ENAM_BODYPART_12
};

#ifdef NON_MATCHING
// Register allocation: the game keeps the source pointer in r5, the destination in r4 and the matrix in r7.
void EnAm_PostLimbDraw(s32 arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    s32 i;
    s32 phi_s3;
    Vec3f* phi_s1;
    Vec3f* phi_s2;
    EnAm* self = (EnAm*)thisx;

    phi_s2 = 0;
    phi_s1 = 0;
    if (limbIndex == 2) {
        phi_s2 = &self->bodyPartsPos[ENAM_BODYPART_0];
        phi_s1 = D_808B1128;
        phi_s3 = ARRAY_COUNT(D_808B1128);
    } else if (limbIndex == 1) {
        phi_s2 = &self->bodyPartsPos[ENAM_BODYPART_9];
        phi_s1 = D_808B117C;
        phi_s3 = ARRAY_COUNT(D_808B117C);
    } else if ((limbIndex == 4) || (limbIndex == 3)) {
        phi_s2 = (limbIndex == 4) ? &self->bodyPartsPos[ENAM_BODYPART_5] : &self->bodyPartsPos[ENAM_BODYPART_7];
        phi_s1 = D_808B1164;
        phi_s3 = ARRAY_COUNT(D_808B1164);
    } else {
        phi_s3 = 0;
    }
    for (i = 0; i < phi_s3; i++, phi_s2++, phi_s1++) {
        FUN_00224540(phi_s2, mtx, phi_s1);
    }
}
#endif
}
