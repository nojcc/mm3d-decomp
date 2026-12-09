/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Grass_Carry/z_obj_grass_carry.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - ObjGrassCarry_Init stores the actor model func_003B9C2C makes (MM3D only) and ObjGrassCarry_Destroy frees it
 *   with func_0048E654 after mm's body.
 * - ObjGrassCarry_AwaitSpawnManager and ObjGrassCarry_Idle compare activeGrassCarry != params (mm's
 *   params != activeGrassCarry).
 * - ObjGrassCarry_Reset clears the rotations, then grassElem, then sets the action (mm sets the action first).
 * - ObjGrassCarry_Main sets the shadow scale before its alpha (mm's alpha first).
 * - ObjGrassCarry_SetupFall sets fallTimer to 90 (mm's 60, 1.5 times at 30 fps), and
 *   ObjGrassCarry_RandScaleVecToZero scales each velocity component's decrease by 2/3 (per-frame step at 30 fps).
 * - ObjGrassCarry_SpawnFragments (context only) spawns FUN_00406344(play) fragments of each kind with the field
 *   keep's display list 11 and & 7 for both scales.
 * FUN_003444a8 (mm's ObjGrassCarry_SetupIdle) is out of line (ObjGrassCarry_Fall calls it); the other helpers are
 * static (MM3D inlines them). ObjGrassCarry_Main, ObjGrassCarry_LiftedUp and ObjGrassCarry_Fall are context
 * (NON_MATCHING): Fall keeps sUnitDirections and sFragmentScales in the file's data, which is placed at its address
 * (symbols/data.csv). ObjGrassCarry_Draw draws the actor model and is not in C.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Grass_Carry/z_obj_grass_carry.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_NONE,
        OC1_ON | OC1_TYPE_PLAYER | OC1_TYPE_2,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00400000, 0x00, 0x02 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 10, 44, 0, { 0, 0, 0 } },
};

static s16 sRotSpeedXTarget = 0;
static s16 sRotSpeedX = 0;
static s16 sRotSpeedYTarget = 0;
static s16 sRotSpeedY = 0;

static Vec3f sUnitDirections[] = {
    { 0.0f, 0.7071f, 0.7071f },
    { 0.7071f, 0.7071f, 0.0f },
    { 0.0f, 0.7071f, -0.7071f },
    { -0.7071f, 0.7071f, 0.0f },
};

static s16 sFragmentScales[] = { 108, 102, 96, 84, 66, 55, 42, 38 };

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -3200, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(terminalVelocity, -17000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 400, ICHAIN_STOP),
};

static void ObjGrassCarry_UpdateVelY(ObjGrassCarry* self) {
    self->actor.velocity.y += self->actor.gravity;
    if (self->actor.velocity.y < self->actor.terminalVelocity) {
        self->actor.velocity.y = self->actor.terminalVelocity;
    }
}

static void ObjGrassCarry_RandScaleVecToZero(Vec3f* velocity, f32 scale) {
    scale += ((Rand_ZeroOne() * 0.2f) - 0.1f) * scale;

    velocity->x -= velocity->x * scale * (2.0f / 3.0f);
    velocity->y -= velocity->y * scale * (2.0f / 3.0f);
    velocity->z -= velocity->z * scale * (2.0f / 3.0f);
}

static void ObjGrassCarry_UpdatePos(ObjGrassCarry* self) {
    ObjGrassCarry_UpdateVelY(self);
    ObjGrassCarry_RandScaleVecToZero(&self->actor.velocity, 0.05f);
    Actor_UpdatePos(&self->actor);
}

static void ObjGrassCarry_UpdateBgCheckInfo(ObjGrassCarry* self, PlayState* play) {
    Actor_UpdateBgCheckInfo(play, &self->actor, 7.5f, 35.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40 |
                                UPDBGCHECKINFO_FLAG_80);
}

static void ObjGrassCarry_SetupAwaitSpawnManager(ObjGrassCarry* self) {
    self->actionFunc = ObjGrassCarry_AwaitSpawnManager;
}

void FUN_003444a8(ObjGrassCarry* self) {
    self->actionFunc = ObjGrassCarry_Idle;
}

static void ObjGrassCarry_Reset(ObjGrassCarry* self) {
    self->actor.world.rot.x = self->actor.world.rot.y = self->actor.world.rot.z = self->actor.shape.rot.x =
        self->actor.shape.rot.y = self->actor.shape.rot.z = 0;
    self->grassElem = NULL;
    self->actionFunc = ObjGrassCarry_Main;
}

static void ObjGrassCarry_SetupLiftedUp(ObjGrassCarry* self) {
    self->actionFunc = ObjGrassCarry_LiftedUp;
}

static void ObjGrassCarry_SetupFall(ObjGrassCarry* self) {
    self->actionFunc = ObjGrassCarry_Fall;
    sRotSpeedXTarget = -0xBB8;
    sRotSpeedYTarget = (Rand_ZeroOne() - 0.5f) * 1600.0f;
    sRotSpeedX = 0;
    sRotSpeedY = 0;
    self->fallTimer = 90;
}

void ObjGrassCarry_Init(Actor* thisx, PlayState* play) {
    ObjGrassCarry* self = (ObjGrassCarry*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    self->actor.colChkInfo.mass = 80;
    ObjGrassCarry_SetupAwaitSpawnManager(self);
    self->model = func_003B9C2C(&self->actor, play, 10, 1);
}

void ObjGrassCarry_Destroy(Actor* thisx, PlayState* play) {
    ObjGrassCarry* self = (ObjGrassCarry*)thisx;

    Collider_DestroyCylinder(play, &self->collider);

    if (self->grassManager != NULL) {
        ObjGrassCarry** carry = &self->grassManager->grassCarry[self->actor.params];

        if (self == *carry) {
            *carry = NULL;
            self->grassManager = NULL;
        }
    }
    func_0048E654(&self->model);
}

void ObjGrassCarry_AwaitSpawnManager(ObjGrassCarry* self, PlayState* play) {
    if (self->grassManager != NULL) {
        if (self->grassManager->activeGrassCarry != self->actor.params) {
            ObjGrassCarry_Reset(self);
        } else {
            FUN_003444a8(self);
        }
    }
}

void ObjGrassCarry_Idle(ObjGrassCarry* self, PlayState* play) {
    if (self->grassManager->activeGrassCarry != self->actor.params) {
        ObjGrassCarry_Reset(self);
    }
}

#ifdef NON_MATCHING
// 4 words off: the argument registers for Actor_HeightDiff and Actor_WorldYawTowardActor are set in the other order.
void ObjGrassCarry_Main(ObjGrassCarry* self, PlayState* play) {
    Actor* thisx = &self->actor;

    if (Actor_HasParent(thisx, play)) {
        ObjGrassCarry_SetupLiftedUp(self);
        if (self->grassElem != NULL) {
            self->grassElem->flags |= OBJ_GRASS_ELEM_REMOVED;
        }
        thisx->draw = ObjGrassCarry_Draw;
        thisx->shape.shadowDraw = ActorShadow_DrawCircle;
        thisx->shape.shadowScale = 1.0f;
        thisx->shape.shadowAlpha = 60;
        self->grassManager->activeGrassCarry ^= 1;
        thisx->room = -1;
        SoundSource_PlaySfxAtFixedWorldPos(play, &thisx->world.pos, 20, NA_SE_PL_PULL_UP_PLANT);
    } else if (self->grassManager->carryGrassElem != NULL) {
        Player* player = GET_PLAYER(play);

        self->grassElem = self->grassManager->carryGrassElem;
        Math_Vec3f_Copy(&thisx->world.pos, &self->grassElem->pos);
        thisx->shape.rot.y = thisx->world.rot.y = self->grassElem->rotY;
        self->dropTable = self->grassElem->dropTable;
        thisx->xzDistToPlayer = Actor_WorldDistXZToActor(&self->actor, &player->actor);
        thisx->playerHeightRel = Actor_HeightDiff(&self->actor, &player->actor);
        thisx->xyzDistToPlayerSq = SQ(thisx->xzDistToPlayer) + SQ(thisx->playerHeightRel);
        thisx->yawTowardsPlayer = Actor_WorldYawTowardActor(&self->actor, &player->actor);
        Actor_OfferCarry(&self->actor, play);
    }
}

// The game keeps self in two registers (one for the inlined ObjGrassCarry_SetupFall) and multiplies each velocity
// component by scale and then 2/3 where armcc folds scale * 2/3 once.
void ObjGrassCarry_LiftedUp(ObjGrassCarry* self, PlayState* play) {
    if (Actor_HasNoParent(&self->actor, play)) {
        ObjGrassCarry_SetupFall(self);
        self->actor.velocity.x = Math_SinS(self->actor.world.rot.y) * self->actor.speed;
        self->actor.velocity.z = Math_CosS(self->actor.world.rot.y) * self->actor.speed;
        self->actor.gravity = -0.1f;
        self->actor.terminalVelocity = -17.0f;
        ObjGrassCarry_UpdatePos(self);
        ObjGrassCarry_UpdateBgCheckInfo(self, play);
        self->actor.gravity = -3.2f;
    } else {
        Vec3f pos;
        s32 bgId;

        CopyF32(&pos.x, &self->actor.world.pos.x);
        pos.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&pos.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &pos);
    }
}

static void ObjGrassCarry_DropCollectible(Vec3f* pos, s16 dropTable, PlayState* play) {
    if ((dropTable & 0x10) == 0) {
        Item_DropCollectibleRandom(play, NULL, pos, dropTable * 0x10);
    }
}

// MM3D spawns FUN_00406344(play) fragments of each kind (3 every 30 frames, else 1), from the field keep's
// fragment display list 11, where mm spawns four of each with gameplay_keep's two leaf display lists.
static void ObjGrassCarry_SpawnFragments(Vec3f* basePos, PlayState* play) {
    Vec3f velocity;
    Vec3f pos;
    s32 i;
    Vec3f* dir;
    s32 count = FUN_00406344(play);

    for (i = 0; i < count; i++) {
        dir = &sUnitDirections[i];

        pos.x = basePos->x + (dir->x * 8.0f);
        pos.y = basePos->y + (dir->y * 8.0f) + 10.0f;
        pos.z = basePos->z + (dir->z * 8.0f);

        velocity.x = (Rand_ZeroOne() - 0.5f) * 8.0f;
        velocity.y = Rand_ZeroOne() * 10.0f;
        velocity.z = (Rand_ZeroOne() - 0.5f) * 8.0f;

        EffectSsKakera_Spawn(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0,
                             sFragmentScales[(s32)(Rand_ZeroOne() * 111.1f) & 7], 0, 0, 80, -1, 2, 11);

        pos.x = basePos->x + (dir->x * 16.0f);
        pos.y = basePos->y + (dir->y * 16.0f) + 10.0f;
        pos.z = basePos->z + (dir->z * 16.0f);

        velocity.x = (Rand_ZeroOne() - 0.5f) * 6.0f;
        velocity.y = Rand_ZeroOne() * 10.0f;
        velocity.z = (Rand_ZeroOne() - 0.5f) * 6.0f;

        EffectSsKakera_Spawn(play, &pos, &velocity, &pos, -100, 64, 40, 3, 0,
                             sFragmentScales[(s32)(Rand_ZeroOne() * 111.1f) & 7], 0, 0, 80, -1, 2, 11);
    }
}

void ObjGrassCarry_Fall(ObjGrassCarry* self, PlayState* play) {
    s16 angle;
    s32 atHit = (self->collider.base.atFlags & AT_HIT) != 0;
    Vec3f pos;
    s32 i;

    if (atHit) {
        self->collider.base.atFlags &= ~AT_HIT;
    }

    self->fallTimer--;

    if ((self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WALL)) || atHit ||
        (self->fallTimer <= 0)) {
        ObjGrassCarry_SpawnFragments(&self->actor.world.pos, play);
        ObjGrassCarry_DropCollectible(&self->actor.world.pos, self->dropTable, play);

        self->actor.draw = NULL;
        self->actor.shape.shadowDraw = NULL;

        if (self->grassManager != NULL) {
            self->actor.room = self->grassManager->actor.room;
        }

        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_PLANT_BROKEN);
        }
        FUN_003444a8(self);
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;

        for (angle = 0, i = 0; i < 4; i++, angle += 0x4000) {
            pos.x = self->actor.world.pos.x + (Math_SinS((s32)(Rand_ZeroOne() * 7200.0f) + angle) * 15.0f);
            pos.z = self->actor.world.pos.z + (Math_CosS((s32)(Rand_ZeroOne() * 7200.0f) + angle) * 15.0f);
            EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 190);
        }

        pos.x = self->actor.world.pos.x;
        pos.z = self->actor.world.pos.z;

        EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 280);
        EffectSsGRipple_Spawn(play, &pos, 300, 700, 0);

        self->actor.terminalVelocity = -3.0f;
        self->actor.velocity.x *= 0.1f;
        self->actor.velocity.y *= 0.4f;
        self->actor.velocity.z *= 0.1f;
        self->actor.gravity *= 0.5f;

        sRotSpeedX >>= 1;
        sRotSpeedXTarget >>= 1;
        sRotSpeedY >>= 1;
        sRotSpeedYTarget >>= 1;
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WATER_TOUCH;
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
    }

    Math_StepToS(&sRotSpeedX, sRotSpeedXTarget, 0x1F4);
    Math_StepToS(&sRotSpeedY, sRotSpeedYTarget, 0xAA);
    self->actor.shape.rot.x += sRotSpeedX;
    self->actor.shape.rot.y += sRotSpeedY;
    ObjGrassCarry_UpdatePos(self);
    ObjGrassCarry_UpdateBgCheckInfo(self, play);

    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

void ObjGrassCarry_Update(Actor* thisx, PlayState* play) {
    ObjGrassCarry* self = (ObjGrassCarry*)thisx;

    if (self->grassManager == NULL) {
        if ((self->actionFunc != ObjGrassCarry_LiftedUp) && (self->actionFunc != ObjGrassCarry_Fall)) {
            Actor_Kill(&self->actor);
            return;
        }
    }

    self->actionFunc(self, play);
}
}
