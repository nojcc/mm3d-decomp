/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ishi/z_en_ishi.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - The file's data is MM3D's: sCutsceneSfxId and sIshiPullRockSfx hold 32-bit sound ids and sCutsceneSfxDuration is
 *   s8 at 30 fps ({ 38, 60 }, mm's { 25, 40 }); sObjectIds holds MM3D's object ids; sIshiItemDrops has no sixth entry
 *   (ITEM00_RUPEE_GREEN); sUnitVecY is EnIshi_DropCollectable's, built on first use (a guarded function-local static).
 * - sIshiThrownXRotationVel and sIshiThrownYRotationVel live in PlayState (ishiThrownXRotationVel and
 *   ishiThrownYRotationVel); EnIshi_Init keeps play in the actor (play) for EnIshi_SetupThrown, which has only `self`.
 * - The actor draws MM3D models: EnIshi_Init clears the four model pointers, EnIshi_WaitForObject makes them
 *   (func_003B9C2C) and EnIshi_Destroy frees them (func_0048E654).
 * - EnIshi_SpawnDebrisSmallRock and EnIshi_SpawnDebrisBoulder pass EffectSsKakera_Spawn a model index (8 or 0, and 6)
 *   where mm passes a display list; EnIshi_SpawnDebrisSmallRock reads ENISHI_GET_USE_OBJECT once (useObject).
 * - Frame counts are x1.5 for 30 fps: hitTimer 5 -> 8, thrownTimer 100 -> 150 (an s16).
 * - EnIshi_Thrown requests no rumble (mm's Rumble_Request).
 * - CutsceneManager_Queue takes a second argument (1), Actor_SpawnAsChildAndCutscene a last one (1), and
 *   CollisionCheck_SetOC is FUN_002130a4.
 * - EnIshi_DropCollectable rotates (0, 1, 0) by the actor's shape rotation in place, where mm uses the matrix stack.
 * - EnIshi_Kill tests csId < 0 where mm tests csId <= CS_ID_NONE.
 * EnIshi_InitCollider, EnIshi_SnapToFloor, EnIshi_DropItem, EnIshi_ApplyGravity, EnIshi_SetVelocity,
 * EnIshi_SpawnBugs, EnIshi_IsUnderwater and the Setup functions are static: MM3D inlines them.
 * The draw functions EnIshi_DrawGameplayKeepSmallRock (0x5183E0) and EnIshi_DrawGameplayKeepBoulder (0x534FF4) draw
 * MM3D models and are not in C; the profile is left out: nothing places it yet.
 * The functions that do not match yet are NON_MATCHING: the file's context, which keeps every static of the file in
 * its .data at the game's offsets.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Ishi/z_en_ishi.h"

extern "C" {

void EnIshi_Init(Actor* thisx, PlayState* play);
void EnIshi_Destroy(Actor* thisx, PlayState* play2);
void FUN_003d02d8(Actor* thisx, PlayState* play);

void EnIshi_SpawnDebrisSmallRock(Actor* thisx, PlayState* play);
void EnIshi_SpawnDebrisBoulder(Actor* thisx, PlayState* play);
void EnIshi_SpawnDustSmallRock(Actor* thisx, PlayState* play);
void EnIshi_SpawnDustBoulder(Actor* thisx, PlayState* play);
void EnIshi_DropCollectable(EnIshi* self, PlayState* play);
static void EnIshi_SetupWaitForObject(EnIshi* self);
void EnIshi_WaitForObject(EnIshi* self, PlayState* play);
static void EnIshi_SetupIdle(EnIshi* self);
void EnIshi_Idle(EnIshi* self, PlayState* play);
static void EnIshi_SetupHeldByPlayer(EnIshi* self);
void EnIshi_HeldByPlayer(EnIshi* self, PlayState* play);
static void EnIshi_SetupThrown(EnIshi* self);
void EnIshi_Thrown(EnIshi* self, PlayState* play);
static void EnIshi_SetupCutsceneExplode(EnIshi* self);
void EnIshi_CutsceneExplode(EnIshi* self, PlayState* play);
static void EnIshi_SetupKill(EnIshi* self);
void EnIshi_Kill(EnIshi* self, PlayState* play);
void EnIshi_DrawGameplayKeepSmallRock(EnIshi* self, PlayState* play);
void EnIshi_DrawGameplayKeepBoulder(EnIshi* self, PlayState* play);
void FUN_003d02c0(Actor* thisx, PlayState* play);
void FUN_003fc7c8(Actor* thisx, PlayState* play); // mm's EnIshi_DrawIshiObject

static f32 sIshiSizes[] = { 0.1f, 0.4f };

static f32 sIshiShapeYOffsets[] = { 58.0f, 80.0f };

static f32 sIshiVelocities[] = { 0.0f, 0.005f };

static u32 sCutsceneSfxId[] = { NA_SE_EV_ROCK_BROKEN, NA_SE_EV_WALL_BROKEN };

static s8 sCutsceneSfxDuration[] = { 38, 60 };

static EnIshiSpawnFunc sIshiSpawnDebrisFuncs[] = { EnIshi_SpawnDebrisSmallRock, EnIshi_SpawnDebrisBoulder };

static EnIshiSpawnFunc sIshiSpawnDustFuncs[] = {
    EnIshi_SpawnDustSmallRock,
    EnIshi_SpawnDustBoulder,
};

static s16 sObjectIds[] = { GAMEPLAY_FIELD_KEEP, OBJECT_ISHI };

static ColliderCylinderInit sCylinderInit[] = {
    {
        {
            COL_MATERIAL_HARD,
            AT_ON | AT_TYPE_PLAYER,
            AC_ON | AC_HARD | AC_TYPE_PLAYER,
            OC1_ON | OC1_TYPE_ALL,
            OC2_TYPE_2,
            COLSHAPE_CYLINDER,
        },
        {
            ELEM_MATERIAL_UNK0,
            { 0x00400000, 0x00, 0x02 },
            { 0x01C37FBE, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 10, 18, -2, { 0, 0, 0 } },
    },
    {
        {
            COL_MATERIAL_HARD,
            AT_ON | AT_TYPE_PLAYER,
            AC_ON | AC_HARD | AC_TYPE_PLAYER,
            OC1_ON | OC1_TYPE_ALL,
            OC2_TYPE_2,
            COLSHAPE_CYLINDER,
        },
        {
            ELEM_MATERIAL_UNK0,
            { 0x00400000, 0x00, 0x02 },
            { 0x01C37BB6, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 55, 70, 0, { 0, 0, 0 } },
    },
};

static CollisionCheckInfoInit sColChkInfoInit = { 0, 12, 60, MASS_IMMOVABLE };

static s16 sIshiSmallRockDebrisScales[] = { 16, 13, 11, 9, 7, 5 };

static s16 sIshiBoulderDebrisScales[] = { 145, 135, 120, 100, 70, 50, 45, 40, 35 };

static s16 sIshiItemDrops[] = {
    ITEM00_NO_DROP, ITEM00_RUPEE_BLUE, ITEM00_RUPEE_RED, ITEM00_RUPEE_PURPLE, ITEM00_ARROWS_30,
};

static InitChainEntry sInitChain[][5] = {
    {
        ICHAIN_F32_DIV1000(gravity, -1200, ICHAIN_CONTINUE),
        ICHAIN_F32_DIV1000(terminalVelocity, -20000, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeDistance, 1200, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_STOP),
    },
    {
        ICHAIN_F32_DIV1000(gravity, -2500, ICHAIN_CONTINUE),
        ICHAIN_F32_DIV1000(terminalVelocity, -20000, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeDistance, 2000, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeScale, 250, ICHAIN_CONTINUE),
        ICHAIN_F32(cullingVolumeDownward, 400, ICHAIN_STOP),
    },
};

static u32 sIshiPullRockSfx[] = { NA_SE_PL_PULL_UP_ROCK, NA_SE_PL_PULL_UP_BIGROCK };

static EnIshiDrawFunc sIshiGameplayKeepObjectDrawFuncs[] = {
    EnIshi_DrawGameplayKeepSmallRock,
    EnIshi_DrawGameplayKeepBoulder,
};

static void EnIshi_InitCollider(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit[ENISHI_GET_SIZE_FLAG(&self->actor)]);
    Collider_UpdateCylinder(&self->actor, &self->collider);
}

static s32 EnIshi_SnapToFloor(EnIshi* self, PlayState* play, f32 yOffset) {
    Vec3f pos;
    s32 bgId;

    CopyF32(&pos.x, &self->actor.world.pos.x);
    pos.y = self->actor.world.pos.y + 30.0f;
    CopyF32(&pos.z, &self->actor.world.pos.z);
    self->actor.floorHeight =
        BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &pos);
    if (self->actor.floorHeight > BGCHECK_Y_MIN) {
        self->actor.world.pos.y = self->actor.floorHeight + yOffset;
        Math_Vec3f_Copy(&self->actor.home.pos, &self->actor.world.pos);
        return true;
    } else {
        return false;
    }
}

void EnIshi_SpawnDebrisSmallRock(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;
    s32 i;
    s16 objectId;
    s32 debrisModel;
    Vec3f velocity;
    Vec3f pos;
    s32 useObject = ENISHI_GET_USE_OBJECT(&self->actor);

    if (!useObject) {
        debrisModel = 8; // gameplay_field_keep's small rock
    } else {
        debrisModel = 0; // object_ishi's small rock
    }

    objectId = sObjectIds[useObject];

    for (i = 0; i < ARRAY_COUNT(sIshiSmallRockDebrisScales); i++) {
        pos.x = ((Rand_ZeroOne() - 0.5f) * 8.0f) + self->actor.world.pos.x;
        pos.y = (Rand_ZeroOne() * 5.0f) + self->actor.world.pos.y + 5.0f;
        pos.z = ((Rand_ZeroOne() - 0.5f) * 8.0f) + self->actor.world.pos.z;
        Math_Vec3f_Copy(&velocity, &self->actor.velocity);

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            velocity.x *= 0.6f;
            velocity.y *= -0.3f;
            velocity.z *= 0.6f;
        } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            velocity.x *= -0.5f;
            velocity.y *= 0.5f;
            velocity.z *= -0.5f;
        }

        velocity.x += (Rand_ZeroOne() - 0.5f) * 11.0f;
        velocity.y += (Rand_ZeroOne() * 7.0f) + 6.0f;
        velocity.z += (Rand_ZeroOne() - 0.5f) * 11.0f;

        // -420: gravity
        // 40:life
        EffectSsKakera_Spawn(play, &pos, &velocity, &pos, -420, ((s32)Rand_Next() > 0) ? 65 : 33, 30, 5, 0,
                             sIshiSmallRockDebrisScales[i], 3, 10, 40, -1, objectId, debrisModel);
    }
}

#ifdef NON_MATCHING
// Same instructions; only the VFP register numbering of the hoisted constants differs.
void EnIshi_SpawnDebrisBoulder(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;
    Vec3f velocity;
    Vec3f pos;
    f32 randMagnitude;
    s16 angle = 0x1000;
    s32 i;
    s16 arg5;
    s16 gravity;

    for (i = 0; i < ARRAY_COUNT(sIshiBoulderDebrisScales); i++) {
        angle += 0x4E20;
        randMagnitude = Rand_ZeroOne() * 10.0f;

        pos.x = (Math_SinS(angle) * randMagnitude) + self->actor.world.pos.x;
        pos.y = (Rand_ZeroOne() * 40.0f) + self->actor.world.pos.y + 5.0f;
        pos.z = (Math_CosS(angle) * randMagnitude) + self->actor.world.pos.z;

        Math_Vec3f_Copy(&velocity, &self->actor.velocity);

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            velocity.x *= 0.9f;
            velocity.y *= -0.8f;
            velocity.z *= 0.9f;
        } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            velocity.x *= -0.9f;
            velocity.y *= 0.8f;
            velocity.z *= -0.9f;
        }

        randMagnitude = Rand_ZeroOne() * 10.0f;
        velocity.x += randMagnitude * Math_SinS(angle);
        velocity.y += (Rand_ZeroOne() * 4.0f) + (Rand_ZeroOne() * i * 0.7f);
        velocity.z += randMagnitude * Math_CosS(angle);

        if (i == 0) {
            arg5 = 41;
            gravity = -450;
        } else if (i < 4) {
            arg5 = 37;
            gravity = -380;
        } else {
            arg5 = 69;
            gravity = -320;
        }

        EffectSsKakera_Spawn(play, &pos, &velocity, &self->actor.world.pos, gravity, arg5, 30, 5, 0,
                             sIshiBoulderDebrisScales[i], 5, 2, 70, 0, GAMEPLAY_FIELD_KEEP, 6);
    }
}
#endif

void EnIshi_SpawnDustSmallRock(Actor* thisx, PlayState* play) {
    Vec3f pos;

    Math_Vec3f_Copy(&pos, &thisx->world.pos);
    if (thisx->bgCheckFlags & BGCHECKFLAG_GROUND) {
        pos.x += 2.0f * thisx->velocity.x;
        pos.y -= 2.0f * thisx->velocity.y;
        pos.z += 2.0f * thisx->velocity.z;
    } else if (thisx->bgCheckFlags & BGCHECKFLAG_WALL) {
        pos.x -= 2.0f * thisx->velocity.x;
        pos.y += 2.0f * thisx->velocity.y;
        pos.z -= 2.0f * thisx->velocity.z;
    }

    // 60: distance from center
    // 3: count of particle
    // 80: scale multiplier
    // 60: scale scale step,
    func_800BBFB0(play, &pos, 60.0f, 3, 80, 60, true);
}

void EnIshi_SpawnDustBoulder(Actor* thisx, PlayState* play) {
    Vec3f pos;

    Math_Vec3f_Copy(&pos, &thisx->world.pos);
    if (thisx->bgCheckFlags & BGCHECKFLAG_GROUND) {
        pos.x += 2.0f * thisx->velocity.x;
        pos.y -= 2.0f * thisx->velocity.y;
        pos.z += 2.0f * thisx->velocity.z;
    } else if (thisx->bgCheckFlags & BGCHECKFLAG_WALL) {
        pos.x -= 2.0f * thisx->velocity.x;
        pos.y += 2.0f * thisx->velocity.y;
        pos.z -= 2.0f * thisx->velocity.z;
    }

    // 140: distance from center
    // 10: count of particle
    // 180: scale multiplier
    // 90: scale scale step,
    func_800BBFB0(play, &pos, 140.0f, 10, 180, 90, true);
}

static void EnIshi_DropItem(EnIshi* self, PlayState* play) {
    if ((ENISHI_GET_SIZE_FLAG(&self->actor) == ISHI_SIZE_SMALL_ROCK) &&
        !ENISHI_GET_IGNORE_DROP_TABLE_FLAG(&self->actor)) {
        Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, ENISHI_GET_DROP_TABLE(&self->actor) * 0x10);
    }
}

#ifdef NON_MATCHING
// The game rotates (0, 1, 0) by the shape rotation with its matrix code inlined (one sinf and cosf per angle,
// skipped for an angle of 0, then the three products), which this does not reproduce.
void EnIshi_DropCollectable(EnIshi* self, PlayState* play) {
    s32 pad;
    s32 collectableItem00Id = sIshiItemDrops[ENISHI_GET_COLLECTABLE_ID(&self->actor)];
    Actor* item;
    Vec3f sp30;
    f32 cosResult;
    f32 verticalVelMagnitude;
    s16 temp_v1_2;

    if (collectableItem00Id >= ITEM00_RUPEE_GREEN) { // not ITEM00_NO_DROP, the 0 index of the list
        item = Item_DropCollectible(play, &self->actor.world.pos,
                                    collectableItem00Id | (ENISHI_GET_COLLECTABLE_FLAG(&self->actor) << 8));
        if (item != NULL) {
            // used for spawning the collectable item drops
            static Vec3fCtor sUnitVecY(0.0f, 1.0f, 0.0f);
            f32 sinY = sinf(BINANG_TO_RAD(self->actor.shape.rot.y));
            f32 cosY = cosf(BINANG_TO_RAD(self->actor.shape.rot.y));
            f32 sinX = sinf(BINANG_TO_RAD(self->actor.shape.rot.x));
            f32 cosX = cosf(BINANG_TO_RAD(self->actor.shape.rot.x));
            f32 sinZ = sinf(BINANG_TO_RAD(self->actor.shape.rot.z));
            f32 cosZ = cosf(BINANG_TO_RAD(self->actor.shape.rot.z));

            sp30.x = (sinY * sinX * cosZ) - (cosY * sinZ);
            sp30.y = cosX * cosZ;
            sp30.z = (cosY * sinX * cosZ) + (sinY * sinZ);
            cosResult = Math3D_Cos(&sp30, &sUnitVecY);
            if (cosResult < 0.707f) {
                temp_v1_2 = Math_Atan2S_XY(sp30.z, sp30.x) - item->world.rot.y;
                if (ABS_ALT(temp_v1_2) > 0x4000) {
                    item->world.rot.y = BINANG_ROT180(item->world.rot.y);
                }
                verticalVelMagnitude = cosResult + 0.5f;
                if (verticalVelMagnitude < 0.5f) {
                    verticalVelMagnitude = 0.5f;
                }
                item->velocity.y *= verticalVelMagnitude;
            }
        }
    }
}
#endif

static void EnIshi_ApplyGravity(EnIshi* self) {
    self->actor.velocity.y += self->actor.gravity;
    if (self->actor.velocity.y < self->actor.terminalVelocity) {
        self->actor.velocity.y = self->actor.terminalVelocity;
    }
}

static void EnIshi_SetVelocity(Vec3f* velocity, f32 scale) {
    scale += ((Rand_ZeroOne() * 0.2f) - 0.1f) * scale;

    velocity->x -= velocity->x * scale;
    velocity->y -= velocity->y * scale;
    velocity->z -= velocity->z * scale;
}

static void EnIshi_SpawnBugs(EnIshi* self, PlayState* play) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_EN_INSECT, self->actor.world.pos.x,
                                          self->actor.world.pos.y, self->actor.world.pos.z, 0, 0, 0,
                                          ENINSECT_PARAMS(true), self->actor.csId, self->actor.halfDaysBits, NULL,
                                          1) == NULL) {
            break;
        }
    }
}

static s32 EnIshi_IsUnderwater(EnIshi* self, PlayState* play) {
    s32 pad;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 bgId;

    if (BgCheck_GetWaterSurface(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z, &waterSurface,
                                &waterBox, &bgId) &&
        (self->actor.world.pos.y < waterSurface)) {
        return true;
    } else {
        return false;
    }
}

#ifdef NON_MATCHING
// The inlined EnIshi_InitCollider gets self and play in second registers in the game (mov r5, r4; mov r9, r6).
void EnIshi_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnIshi* self = (EnIshi*)thisx;
    s32 rockSize = ENISHI_GET_SIZE_FLAG(&self->actor);
    s32 ignoreSnapToFloor = ENISHI_GET_LEVITATE_FLAG(&self->actor);

    if ((rockSize == ISHI_SIZE_SMALL_ROCK) && ignoreSnapToFloor) {
        self->flags |= ISHI_FLAG_CUTSCENE_ROCK;
    }

    Actor_ProcessInitChain(&self->actor, sInitChain[rockSize]);

    self->play = play;
    self->smallRockModel = NULL;
    self->smallRockXluModel = NULL;
    self->boulderModel = NULL;
    self->ishiSmallRockModel = NULL;

    if (play->csCtx.state != CS_STATE_IDLE) {
        self->actor.cullingVolumeDistance += 1000.0f;
    }

    if ((self->actor.shape.rot.y == ISHI_RANDOM_ROTATION_FLAG) && !(self->flags & ISHI_FLAG_CUTSCENE_ROCK)) {
        self->actor.shape.rot.y = self->actor.world.rot.y = Rand_Next() >> 0x10;
    }

    Actor_SetScale(&self->actor, sIshiSizes[rockSize]);
    EnIshi_InitCollider(&self->actor, play);

    if ((rockSize == ISHI_SIZE_SILVER_BOULDER) && Flags_GetSwitch(play, ENISHI_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
        return;
    }

    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &sColChkInfoInit);

    if (rockSize == ISHI_SIZE_SILVER_BOULDER) {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.shape.shadowScale = 2.3f;
    } else {
        self->actor.shape.shadowScale = 2.4f;
        self->actor.shape.shadowAlpha = 160;
    }

    self->actor.shape.yOffset = sIshiShapeYOffsets[rockSize];

    if (!ignoreSnapToFloor && !EnIshi_SnapToFloor(self, play, 0)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (EnIshi_IsUnderwater(self, play)) {
        self->flags |= ISHI_FLAG_UNDERWATER;
    }

    self->objectSlot = Object_GetSlot(&play->objectCtx, sObjectIds[ENISHI_GET_USE_OBJECT(&self->actor)]);
    if (self->objectSlot <= OBJECT_SLOT_NONE) {
        Actor_Kill(&self->actor);
        return;
    }

    EnIshi_SetupWaitForObject(self);
}
#endif

void EnIshi_Destroy(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnIshi* self = (EnIshi*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->smallRockModel);
    func_0048E654(&self->smallRockXluModel);
    func_0048E654(&self->boulderModel);
    func_0048E654(&self->ishiSmallRockModel);
}

static void EnIshi_SetupWaitForObject(EnIshi* self) {
    self->actionFunc = EnIshi_WaitForObject;
}

#ifdef NON_MATCHING
// play and self + 0x200 in r5/r6 the other way round; the draw store is scheduled after the first argument registers in
// the game.
void EnIshi_WaitForObject(EnIshi* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.objectSlot = self->objectSlot;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        if (!ENISHI_GET_USE_OBJECT(&self->actor)) {
            self->actor.draw = FUN_003d02c0;
            self->smallRockModel = func_003B9C2C(&self->actor, play, 8, 1);
            self->smallRockXluModel = func_003B9C2C(&self->actor, play, 9, 1);
            self->boulderModel = func_003B9C2C(&self->actor, play, 7, 1);
        } else {
            self->actor.draw = FUN_003fc7c8;
            self->ishiSmallRockModel = func_003B9C2C(&self->actor, play, 0, 1);
        }
        EnIshi_SetupIdle(self);
    }
}
#endif

static void EnIshi_SetupIdle(EnIshi* self) {
    self->actionFunc = EnIshi_Idle;
}

#ifdef NON_MATCHING
// Same instructions bar register choice: colliderACHit and cutsceneRock in r6/r7 the other way round, and r0/r1
// swapped through the held and drop paths.
void EnIshi_Idle(EnIshi* self, PlayState* play) {
    s32 pad;
    s32 rockSize = ENISHI_GET_SIZE_FLAG(&self->actor);
    s32 colliderACHit = (self->collider.base.acFlags & AC_HIT) != 0;
    s32 cutsceneRock = self->flags & ISHI_FLAG_CUTSCENE_ROCK;

    if (colliderACHit) {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    if (Actor_HasParent(&self->actor, play)) { // has been picked up by player
        EnIshi_SetupHeldByPlayer(self);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, sIshiPullRockSfx[rockSize]);
        if (ENISHI_GET_SPAWN_BUGS_FLAG(&self->actor)) {
            EnIshi_SpawnBugs(self, play);
        }
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        return;
    }

    if (colliderACHit && (rockSize == ISHI_SIZE_SMALL_ROCK) &&
        (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x508)) {
        if (cutsceneRock) {
            EnIshi_DropCollectable(self, play);
            EnIshi_SetupCutsceneExplode(self);
            return;
        }
        EnIshi_DropItem(self, play);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, sCutsceneSfxDuration[rockSize],
                                           sCutsceneSfxId[rockSize]);
        sIshiSpawnDebrisFuncs[rockSize](&self->actor, play);
        sIshiSpawnDustFuncs[rockSize](&self->actor, play);
        Actor_Kill(&self->actor);
        return;
    }

    if (colliderACHit) {
        self->hitTimer = 8;
    }

    if ((self->actor.xzDistToPlayer < 600.0f) || cutsceneRock) {
        if (self->hitTimer > 0) {
            self->hitTimer--;
            if (self->hitTimer == 0) {
                self->collider.base.colMaterial = sCylinderInit[rockSize].base.colMaterial;
            } else {
                self->collider.base.colMaterial = COL_MATERIAL_NONE;
            }
        }

        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

        // pick up mechanic
        if ((self->actor.xzDistToPlayer < 90.0f) && !cutsceneRock) {
            if (rockSize == ISHI_SIZE_SILVER_BOULDER) {
                Actor_OfferGetItem(&self->actor, play, GI_NONE, 80.0f, 20.0f);
            } else {
                Actor_OfferGetItem(&self->actor, play, GI_NONE, 50.0f, 10.0f);
            }
        }
    }
}
#endif

static void EnIshi_SetupHeldByPlayer(EnIshi* self) {
    self->actionFunc = EnIshi_HeldByPlayer;
    self->actor.room = -1;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
}

#ifdef NON_MATCHING
// Register choice only: the game keeps r0 free through the room store and the inlined EnIshi_SetupThrown's last
// stores (r1-r3 where armcc uses r0-r2), and adds 20.0f to world.pos.y with the operands the other way round.
void EnIshi_HeldByPlayer(EnIshi* self, PlayState* play) {
    s32 pad;

    if (Actor_HasNoParent(&self->actor, play)) { // player has tossed us
        self->actor.room = play->roomNum;
        if (ENISHI_GET_SIZE_FLAG(&self->actor) == ISHI_SIZE_SILVER_BOULDER) {
            Flags_SetSwitch(play, ENISHI_GET_SWITCH_FLAG(&self->actor));
        }
        EnIshi_SetupThrown(self);
        EnIshi_ApplyGravity(self);
        EnIshi_SetVelocity(&self->actor.velocity, sIshiVelocities[ENISHI_GET_SIZE_FLAG(&self->actor)]);
        Actor_UpdatePos(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 7.5f, 35.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40 |
                                    UPDBGCHECKINFO_FLAG_80);
    } else { // still being held, follow player
        Vec3f pos;
        s32 bgId;

        CopyF32(&pos.x, &self->actor.world.pos.x);
        pos.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&pos.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &pos);
    }
}
#endif

static void EnIshi_SetupThrown(EnIshi* self) {
    f32 randomStart;

    self->actor.velocity.x = Math_SinS(self->actor.world.rot.y) * self->actor.speed;
    self->actor.velocity.z = Math_CosS(self->actor.world.rot.y) * self->actor.speed;
    if (!ENISHI_GET_SIZE_FLAG(&self->actor)) {
        randomStart = Rand_ZeroOne() - 0.9f;
        self->play->ishiThrownXRotationVel = randomStart * 11000.0f;
        self->play->ishiThrownYRotationVel = ((Rand_ZeroOne() - 0.5f) * 3000.0f) * (fabsf(randomStart) + 0.1f);
    } else {
        randomStart = Rand_ZeroOne() - 0.5f;
        self->play->ishiThrownXRotationVel = randomStart * 6000.0f;
        self->play->ishiThrownYRotationVel = ((Rand_ZeroOne() - 0.5f) * 1200.0f) * (fabsf(randomStart) + 0.5f);
    }

    self->actor.colChkInfo.mass = 200;
    self->thrownTimer = 150;
    self->actionFunc = EnIshi_Thrown;
}

#ifdef NON_MATCHING
// Register allocation: the game keeps the inlined EnIshi_SetVelocity's scale in s17 and its result in s16 (d8-d9
// saved), where armcc computes into s1; r0/r1 swapped in the ripple's argument setup.
void EnIshi_Thrown(EnIshi* self, PlayState* play) {
    s32 pad;
    s32 rockSize = ENISHI_GET_SIZE_FLAG(&self->actor);
    s16 pad2;
    s32 i;
    s16 spashAngle;
    Vec3f pos;
    s32 colliderATHit = (self->collider.base.atFlags & AT_HIT) != 0;

    if (colliderATHit) {
        self->collider.base.atFlags &= ~AT_HIT;
    }

    self->thrownTimer--;

    if ((self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_WALL)) || colliderATHit ||
        (self->thrownTimer <= 0)) {
        EnIshi_DropItem(self, play);
        sIshiSpawnDebrisFuncs[rockSize](&self->actor, play);

        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, sCutsceneSfxDuration[rockSize],
                                               sCutsceneSfxId[rockSize]);
            sIshiSpawnDustFuncs[rockSize](&self->actor, play);
        }

        if (rockSize == ISHI_SIZE_SILVER_BOULDER) {
            s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

            Quake_SetSpeed(quakeIndex, 17232);
            Quake_SetPerturbations(quakeIndex, 3, 0, 0, 0);
            Quake_SetDuration(quakeIndex, 7);
        }

        Actor_Kill(&self->actor);
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        if (rockSize == ISHI_SIZE_SMALL_ROCK) {
            CopyF32(&pos.x, &self->actor.world.pos.x);
            pos.y = self->actor.world.pos.y + self->actor.depthInWater;
            CopyF32(&pos.z, &self->actor.world.pos.z);
            EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 350);
            EffectSsGRipple_Spawn(play, &pos, 150, 650, 0);
        } else {
            pos.y = self->actor.world.pos.y + self->actor.depthInWater;

            for (spashAngle = 0, i = 0; i < 11; i++, spashAngle += 0x1746) {
                pos.x = self->actor.world.pos.x + (Math_SinS((s32)(Rand_ZeroOne() * 2000.0f) + spashAngle) * 50.0f);
                pos.z = self->actor.world.pos.z + (Math_CosS((s32)(Rand_ZeroOne() * 2000.0f) + spashAngle) * 50.0f);
                EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 350);
            }

            CopyF32(&pos.x, &self->actor.world.pos.x);
            CopyF32(&pos.z, &self->actor.world.pos.z);
            EffectSsGRipple_Spawn(play, &pos, 500, 900, 4);
        }

        self->actor.terminalVelocity = -6.0f;
        self->actor.velocity.x *= 0.12f;
        self->actor.velocity.y *= 0.4f;
        self->actor.velocity.z *= 0.12f;
        self->actor.gravity *= 0.5f;

        play->ishiThrownXRotationVel >>= 2;
        play->ishiThrownYRotationVel >>= 2;

        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WATER_TOUCH;
    }

    Math_StepToF(&self->actor.shape.yOffset, 0.0f, 2.0f);
    EnIshi_ApplyGravity(self);
    EnIshi_SetVelocity(&self->actor.velocity, sIshiVelocities[rockSize]);
    Actor_UpdatePos(&self->actor);
    self->actor.shape.rot.x += play->ishiThrownXRotationVel;
    self->actor.shape.rot.y += play->ishiThrownYRotationVel;
    Actor_UpdateBgCheckInfo(play, &self->actor, 7.5f, 35.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40 |
                                UPDBGCHECKINFO_FLAG_80);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
}
#endif

static void EnIshi_SetupCutsceneExplode(EnIshi* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = EnIshi_CutsceneExplode;
}

#ifdef NON_MATCHING
// The game loads EnIshi_Kill first and stores draw through a writeback (str r1, [r4, #0x144]!) before the actionFunc.
void EnIshi_CutsceneExplode(EnIshi* self, PlayState* play) {
    s32 pad;
    s32 rockSize = ENISHI_GET_SIZE_FLAG(&self->actor);

    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, sCutsceneSfxDuration[rockSize],
                                           sCutsceneSfxId[rockSize]);
        sIshiSpawnDebrisFuncs[rockSize](&self->actor, play);
        sIshiSpawnDustFuncs[rockSize](&self->actor, play);
        self->actor.draw = NULL;
        EnIshi_SetupKill(self);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif

static void EnIshi_SetupKill(EnIshi* self) {
    self->actionFunc = EnIshi_Kill;
}

void EnIshi_Kill(EnIshi* self, PlayState* play) {
    if (self->actor.csId < 0) {
        Actor_Kill(&self->actor);
    } else if (CutsceneManager_GetCurrentCsId() != self->actor.csId) {
        Actor_Kill(&self->actor);
    }
}

void FUN_003d02d8(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;

    self->actionFunc(self, play);
}

void FUN_003d02c0(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;

    sIshiGameplayKeepObjectDrawFuncs[ENISHI_GET_SIZE_FLAG(&self->actor)](self, play);
}

// 0x3FC7C8, mm's EnIshi_DrawIshiObject (EnIshi_WaitForObject sets it): draws object_ishi's rock with a copy of the
// actor's matrix.
void FUN_003fc7c8(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->ishiSmallRockModel != NULL) {
        FUN_001fe898(self->ishiSmallRockModel, &mtx);
        FUN_0020a898(self->ishiSmallRockModel, 0);
    }
}
}
