/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kusa/z_en_kusa.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - mm's file-level rotSpeedXtarget, rotSpeedX, rotSpeedYtarget, rotSpeedY, D_809366B0 and D_809366B4 are PlayState
 *   fields in MM3D (z3Dplay.h), so EnKusa_SetupFall takes play; the rest of the file's data is placed at its
 *   addresses (symbols/data.csv). EnKusa_Update reads mm's roomCtx.curRoom.type as play->roomType.
 * - EnKusa_SetScaleSmall sets scale.y, then scale.x and scale.z in one assignment (mm: y, x, z), and
 *   EnKusa_SetupRegrow clears isCut after copying the rotation (mm: before).
 * - EnKusa_Init (not matched) zeroes MM3D's unk_25C and unk_260 before the collider, kills the actor for an
 *   objectSlot below 0 (mm: at most OBJECT_SLOT_NONE) and ends with FUN_001b654c(actor.unk_17C, 0).
 * - EnKusa_SpawnFragments (context only) spawns FUN_00406344(play) fragments of each kind with MM3D's two spawners.
 * - EnKusa_WaitObject (not matched) makes the models of the bush or the grass (0x25FA14, 0x25FA54) and sets bit 3 of
 *   actor.unk_020[0] It
 *   sets objectSlot before the draw function (0x25F9E4; mm: after).
 * The helpers MM3D inlines are static; EnKusa_SpawnFragments, which it calls, is not.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Kusa/z_en_kusa.h"

extern "C" {

s16 D_80936CD8;
s16 D_80936CDA;
s16 D_80936CDC;
s16 D_80936CDE;
s16 D_80936CE0;
u32 kusaGameplayFrames;

static s16 sObjectIds[] = { GAMEPLAY_FIELD_KEEP, OBJECT_KUSA, OBJECT_KUSA, OBJECT_KUSA };

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_PLAYER | OC1_TYPE_2,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00400000, 0x00, 0x02 },
        { 0x0580C71C, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 6, 44, 0, { 0, 0, 0 } },
};

static CollisionCheckInfoInit sColChkInfoInit = { 0, 12, 30, MASS_IMMOVABLE };

static Vec3f sUnitDirections[] = {
    { 0.0f, 0.7071f, 0.7071f },
    { 0.7071f, 0.7071f, 0.0f },
    { 0.0f, 0.7071f, -0.7071f },
    { -0.7071f, 0.7071f, 0.0f },
};

static s16 sFragmentScales[] = { 108, 102, 96, 84, 66, 55, 42, 38 };

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 400, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -3200, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(terminalVelocity, -17000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 1200, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 200, ICHAIN_STOP),
};

static void EnKusa_SetScaleSmall(EnKusa* self) {
    self->actor.scale.y = 160.0f * 0.001f;
    self->actor.scale.x = self->actor.scale.z = 120.0f * 0.001f;
}

static void EnKusa_SetupInteract(EnKusa* self) {
    self->actionFunc = EnKusa_WaitForInteract;
    self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
}

static void EnKusa_SetupRegrow(EnKusa* self) {
    self->actionFunc = EnKusa_Regrow;
    EnKusa_SetScaleSmall(self);
    self->actor.shape.rot = self->actor.home.rot;
    self->isCut = false;
}

#ifdef NON_MATCHING
static s32 EnKusa_SnapToFloor(EnKusa* self, PlayState* play, f32 yOffset) {
    s32 pad;
    CollisionPoly* poly;
    Vec3f pos;
    s32 bgId;
    f32 floorY;

    CopyF32(&pos.x, &self->actor.world.pos.x);
    pos.y = self->actor.world.pos.y + 30.0f;
    CopyF32(&pos.z, &self->actor.world.pos.z);

    floorY = BgCheck_EntityRaycastFloor5(&play->colCtx, &poly, &bgId, &self->actor, &pos);
    if (floorY > BGCHECK_Y_MIN) {
        self->actor.world.pos.y = floorY + yOffset;
        Math_Vec3f_Copy(&self->actor.home.pos, &self->actor.world.pos);
        return true;
    } else {
        return false;
    }
}

static void EnKusa_UpdateVelY(EnKusa* self) {
    self->actor.velocity.y += self->actor.gravity;
    if (self->actor.velocity.y < self->actor.terminalVelocity) {
        self->actor.velocity.y = self->actor.terminalVelocity;
    }
}

static void EnKusa_RandScaleVecToZero(Vec3f* vec, f32 scaleFactor) {
    scaleFactor += ((Rand_ZeroOne() * 0.2f) - 0.1f) * scaleFactor;
    vec->x -= vec->x * scaleFactor;
    vec->y -= vec->y * scaleFactor;
    vec->z -= vec->z * scaleFactor;
}

static void EnKusa_SetupWaitObject(EnKusa* self) {
    self->actionFunc = EnKusa_WaitObject;
}

static void EnKusa_SetupFall(EnKusa* self, PlayState* play) {
    self->actionFunc = EnKusa_Fall;
    play->rotSpeedXtarget = -0xBB8;
    play->rotSpeedYtarget = (Rand_ZeroOne() - 0.5f) * 1600.0f;
    play->rotSpeedX = 0;
    play->rotSpeedY = 0;
    self->timer = 0;
}

static void EnKusa_DropCollectible(EnKusa* self, PlayState* play) {
    s32 collectible;
    s32 collectableParams;

    if ((KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_GRASS) || (KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_BUSH)) {
        if (!KUSA_GET_PARAM_0C(&self->actor)) {
            Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos,
                                       KUSA_GET_RAND_COLLECTIBLE_ID(&self->actor) * 0x10);
        }
    } else if (KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_REGROWING_GRASS) {
        Item_DropCollectible(play, &self->actor.world.pos, 3);
    } else { // ENKUSA_TYPE_GRASS_2
        collectible = func_800A8150(KUSA_GET_PARAM_FC(&self->actor));
        if (collectible >= 0) {
            collectableParams = KUSA_GET_COLLECTIBLE_ID(&self->actor);
            Item_DropCollectible(play, &self->actor.world.pos, (collectableParams << 8) | collectible);
        }
    }
}

static void EnKusa_SetupUprootedWaitRegrow(EnKusa* self) {
    CopyF32(&self->actor.world.pos.x, &self->actor.home.pos.x);
    self->actor.world.pos.y = self->actor.home.pos.y - 9.0f;
    CopyF32(&self->actor.world.pos.z, &self->actor.home.pos.z);
    EnKusa_SetScaleSmall(self);
    self->timer = 0;
    self->actor.shape.rot = self->actor.home.rot;
    self->actionFunc = EnKusa_UprootedWaitRegrow;
}

static s32 EnKusa_IsUnderwater(EnKusa* self, PlayState* play) {
    s32 pad;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 bgId;

    if (BgCheck_GetWaterSurface(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z, &waterSurface,
                                &waterBox, &bgId) &&
        (self->actor.world.pos.y < waterSurface)) {
        return true;
    }
    return false;
}

static void EnKusa_InitCollider(Actor* thisx, PlayState* play) {
    EnKusa* self = (EnKusa*)thisx;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    Collider_UpdateCylinder(thisx, &self->collider);
}

// Context for the file's data: MM3D spawns FUN_00406344(play) fragments of each kind (3 every 30 frames, else 1)
// with its own two effect spawners, not mm's four. Not compared with the game.
void EnKusa_SpawnFragments(EnKusa* self, PlayState* play) {
    Vec3f velocity;
    Vec3f pos;
    s32 i;
    s32 scaleIndex;
    Vec3f* directon;
    s32 count;
    s32 objectId = 1;
    s32 middleDList = 2;
    s32 tipDList = 1;

    if (KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_BUSH) {
        tipDList = 11;
        objectId = 2;
        middleDList = 11;
    }
    count = FUN_00406344(play);
    for (i = 0; i < count; i++) {
        directon = &sUnitDirections[i];

        pos.x = self->actor.world.pos.x + (directon->x * self->actor.scale.x * 20.0f);
        pos.y = self->actor.world.pos.y + (directon->y * self->actor.scale.y * 20.0f) + 10.0f;
        pos.z = self->actor.world.pos.z + (directon->z * self->actor.scale.z * 20.0f);
        velocity.x = (Rand_ZeroOne() - 0.5f) * 8.0f;
        velocity.y = Rand_ZeroOne() * 10.0f;
        velocity.z = (Rand_ZeroOne() - 0.5f) * 8.0f;

        if (KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_BUSH) {
            scaleIndex = (s32)(Rand_ZeroOne() * 111.1f) & 7;
            FUN_0038e438(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0, sFragmentScales[scaleIndex], 0, 0, 80, -1,
                         objectId, middleDList);
        } else {
            scaleIndex = (s32)(Rand_ZeroOne() * 111.1f) & 7;
            FUN_003f3338(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0, sFragmentScales[scaleIndex], 0, 0, 80, -1,
                         middleDList);
        }

        pos.x = self->actor.world.pos.x + (directon->x * self->actor.scale.x * 40.0f);
        pos.y = self->actor.world.pos.y + (directon->y * self->actor.scale.y * 40.0f) + 10.0f;
        pos.z = self->actor.world.pos.z + (directon->z * self->actor.scale.z * 40.0f);
        velocity.x = (Rand_ZeroOne() - 0.5f) * 6.0f;
        velocity.y = Rand_ZeroOne() * 10.0f;
        velocity.z = (Rand_ZeroOne() - 0.5f) * 6.0f;

        if (KUSA_GET_TYPE(&self->actor) == ENKUSA_TYPE_BUSH) {
            scaleIndex = (s32)(Rand_ZeroOne() * 111.1f) % 7;
            FUN_0038e438(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0, sFragmentScales[scaleIndex], 0, 0, 80, -1,
                         objectId, tipDList);
        } else {
            scaleIndex = (s32)(Rand_ZeroOne() * 111.1f) % 7;
            FUN_003f3338(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0, sFragmentScales[scaleIndex], 0, 0, 80, -1,
                         tipDList);
        }
    }
}

// 113 words off: the game copies self into a second register for each inlined helper (EnKusa_InitCollider,
// EnKusa_SnapToFloor, EnKusa_IsUnderwater), and the allocation differs from there.
void EnKusa_Init(Actor* thisx, PlayState* play) {
    EnKusa* self = (EnKusa*)thisx;
    s32 pad;
    s32 kusaType = KUSA_GET_TYPE(&self->actor);

    Actor_ProcessInitChain(&self->actor, sInitChain);

    if (play->csCtx.state != CS_STATE_IDLE) {
        self->actor.cullingVolumeDistance += 1000.0f;
    }
    self->unk_25C = 0;
    self->unk_260 = 0;
    EnKusa_InitCollider(&self->actor, play);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &sColChkInfoInit);

    if (kusaType == ENKUSA_TYPE_BUSH) {
        self->actor.shape.shadowScale = 1.0f;
        self->actor.shape.shadowAlpha = 60;
    } else {
        self->actor.shape.shadowScale = 0.9f;
        self->actor.shape.shadowAlpha = 70;
    }

    if (self->actor.shape.rot.y == 0) {
        self->actor.shape.rot.y = (Rand_Next() >> 0x10);
        self->actor.home.rot.y = self->actor.shape.rot.y;
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
    if (!EnKusa_SnapToFloor(self, play, 0.0f)) {
        Actor_Kill(&self->actor);
        return;
    }
    if (EnKusa_IsUnderwater(self, play)) {
        self->isInWater |= 1;
    }

    self->objectSlot = Object_GetSlot(&play->objectCtx, sObjectIds[(KUSA_GET_TYPE(&self->actor))]);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    EnKusa_SetupWaitObject(self);
    if (play->D_809366B4) {
        D_80936CD8 = Rand_Next() >> 0x10;
        D_80936CDA = Rand_Next() >> 0x10;
        D_80936CDC = Rand_Next() >> 0x10;
        D_80936CDE = Rand_Next() >> 0x10;
        D_80936CE0 = Rand_Next() >> 0x10;
        play->D_809366B4 = false;
        EnKusa_Sway();
        kusaGameplayFrames = play->gameplayFrames;
    }
    self->kusaMtxIdx = play->D_809366B0 & 7;
    play->D_809366B0++;
    FUN_001b654c((ModelMaterial*)self->actor.unk_17C, 0);
}

// 9 words off: the room and actionFunc stores take r0/r1 where the game's take r1/r2, and pos.y's add takes
// s0/s1 the other way round (with plain float copies the add is right but x and z copy through VFP).
void EnKusa_LiftedUp(EnKusa* self, PlayState* play) {
    s32 pad;
    Vec3f pos;
    s32 bgId;

    if (Actor_HasNoParent(&self->actor, play)) {
        self->actor.room = play->roomNum;
        EnKusa_SetupFall(self, play);
        self->actor.velocity.x = self->actor.speed * Math_SinS(self->actor.world.rot.y);
        self->actor.velocity.z = self->actor.speed * Math_CosS(self->actor.world.rot.y);
        self->actor.colChkInfo.mass = 80;
        self->actor.gravity = -0.1f;
        EnKusa_UpdateVelY(self);
        EnKusa_RandScaleVecToZero(&self->actor.velocity, 0.005f);
        Actor_UpdatePos(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 7.5f, 35.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40 |
                                    UPDBGCHECKINFO_FLAG_80);
        self->actor.gravity = -3.2f;
    } else {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        pos.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&pos.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &pos);
    }
}

// 115 words off: the game copies self into a second register for the inlined EnKusa_DropCollectible and
// EnKusa_SetupUprootedWaitRegrow, and the allocation differs from there.
void EnKusa_Fall(EnKusa* self, PlayState* play) {
    s32 pad;
    s32 wasHit;
    Vec3f contactPos;
    s32 i;
    s16 angleOffset;

    wasHit = (self->collider.base.atFlags & AT_HIT) != 0;

    if (wasHit) {
        self->collider.base.atFlags &= ~AT_HIT;
    }
    self->timer++;
    if ((self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WALL)) || wasHit ||
        (self->timer >= 100)) {
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_PLANT_BROKEN);
        }
        EnKusa_SpawnFragments(self, play);
        EnKusa_DropCollectible(self, play);
        switch (KUSA_GET_TYPE(&self->actor)) {
            case ENKUSA_TYPE_BUSH:
            case ENKUSA_TYPE_GRASS:
                Actor_Kill(&self->actor);
                break;

            case ENKUSA_TYPE_REGROWING_GRASS:
                EnKusa_SetupUprootedWaitRegrow(self);
                self->actor.shape.shadowDraw = NULL;
                break;

            default:
                break;
        }

    } else {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
            contactPos.y = self->actor.world.pos.y + self->actor.depthInWater;
            for (angleOffset = 0, i = 0; i < 4; i++, angleOffset += 0x4000) {
                contactPos.x =
                    self->actor.world.pos.x + (Math_SinS((s32)(Rand_ZeroOne() * 7200.0f) + angleOffset) * 15.0f);
                contactPos.z =
                    self->actor.world.pos.z + (Math_CosS((s32)(Rand_ZeroOne() * 7200.0f) + angleOffset) * 15.0f);
                EffectSsGSplash_Spawn(play, &contactPos, NULL, NULL, 0, 190);
            }
            CopyF32(&contactPos.x, &self->actor.world.pos.x);
            CopyF32(&contactPos.z, &self->actor.world.pos.z);
            EffectSsGSplash_Spawn(play, &contactPos, NULL, NULL, 0, 280);
            EffectSsGRipple_Spawn(play, &contactPos, 300, 700, 0);
            self->actor.terminalVelocity = -3.0f;
            self->actor.velocity.x *= 0.1f;
            self->actor.velocity.y *= 0.4f;
            self->actor.velocity.z *= 0.1f;
            self->actor.gravity *= 0.5f;
            play->rotSpeedX >>= 1;
            play->rotSpeedXtarget >>= 1;
            play->rotSpeedY >>= 1;
            play->rotSpeedYtarget >>= 1;
            self->actor.bgCheckFlags &= ~BGCHECKFLAG_WATER_TOUCH;
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
        }
        EnKusa_UpdateVelY(self);
        Math_StepToS(&play->rotSpeedX, play->rotSpeedXtarget, 500);
        Math_StepToS(&play->rotSpeedY, play->rotSpeedYtarget, 170);
        self->actor.shape.rot.x += play->rotSpeedX;
        self->actor.shape.rot.y += play->rotSpeedY;
        EnKusa_RandScaleVecToZero(&self->actor.velocity, 0.05f);
        Actor_UpdatePos(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 7.5f, 35.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40 |
                                    UPDBGCHECKINFO_FLAG_80);
        Collider_UpdateCylinder(&self->actor, &self->collider);
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

void EnKusa_Update(Actor* thisx, PlayState* play2) {
    EnKusa* self = (EnKusa*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);

    if (self->isCut) {
        self->actor.shape.yOffset = -6.25f;
    } else {
        self->actor.shape.yOffset = 0.0f;
    }
    if ((kusaGameplayFrames != play->gameplayFrames) && (play->roomType == ROOM_TYPE_NORMAL)) {
        EnKusa_Sway();
        kusaGameplayFrames = play->gameplayFrames;
    }
}

void EnKusa_UprootedWaitRegrow(EnKusa* self, PlayState* play) {
    self->timer++;
    if (self->timer > 120) {
        if (Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.6f) && (self->timer >= 170)) {
            EnKusa_SetupRegrow(self);
        }
    }
}

void EnKusa_Regrow(EnKusa* self, PlayState* play) {
    s32 isFullyGrown = 1;

    isFullyGrown &= Math_StepToF(&self->actor.scale.y, 0.4f, 0.014f);
    isFullyGrown &= Math_StepToF(&self->actor.scale.x, 0.4f, 0.011f);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    if (isFullyGrown) {
        Actor_SetScale(&self->actor, 0.4f);
        EnKusa_SetupInteract(self);
        self->collider.base.ocFlags1 &= ~OC1_TYPE_PLAYER;
    }
}

void EnKusa_CutWaitRegrow(EnKusa* self, PlayState* play) {
    self->timer++;
    if (self->timer >= 120) {
        EnKusa_SetupRegrow(self);
    }
}

#ifdef NON_MATCHING
static void EnKusa_SetupCut(EnKusa* self) {
    switch (KUSA_GET_TYPE(&self->actor)) {
        case ENKUSA_TYPE_GRASS:
        case ENKUSA_TYPE_GRASS_2:
            self->actionFunc = FUN_002602c0;
            break;

        case ENKUSA_TYPE_REGROWING_GRASS:
            self->actionFunc = EnKusa_CutWaitRegrow;
            break;

        default:
            break;
    }
    self->timer = 0;
}

// About 26 words off: the registers of the inlined setups and of the model calls' arguments.
void EnKusa_WaitObject(EnKusa* self, PlayState* play) {
    s32 pad;

    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        s32 kusaType = KUSA_GET_TYPE(&self->actor);

        if (self->isCut) {
            EnKusa_SetupCut(self);
        } else {
            EnKusa_SetupInteract(self);
        }
        self->actor.objectSlot = self->objectSlot;
        if (kusaType == ENKUSA_TYPE_BUSH) {
            self->actor.draw = FUN_004cb21c;
            FUN_001f4fec(&self->actor, play, &self->unk_25C, 10, 0);
            self->actor.unk_020[0] |= 8;
        } else {
            self->actor.draw = FUN_004e3214;
            FUN_001f4fec(&self->actor, play, &self->unk_25C, 0, &self->unk_260, 1, 0);
            self->actor.unk_020[0] |= 8;
        }
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }
}
#endif
}
