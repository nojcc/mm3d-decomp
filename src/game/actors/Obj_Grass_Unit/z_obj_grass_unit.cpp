/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Grass_Unit/z_obj_grass_unit.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's changes:
 * mm's file-level sInitialized, sGrassManager, sGrassCarry0 and sGrassCarry1 live in PlayState (0xCD5F..0xCD68);
 * Actor_Spawn takes an eleventh argument, 1; and ObjGrassUnit_Init sets the group's unk_FF to 10.
 * ObjGrassUnit_Init uses CopyF32 (2 sites) for the group's homePos.x and homePos.z, which the game copies through
 * core registers. */
#include "game/actors/Obj_Grass_Unit/z_obj_grass_unit.h"

extern "C" {

// Neat circular pattern with a single bush in the center
static VecPolar sGrassPatternCircle[] = {
    { 0.0f, 0x0000 },  { 80.0f, 0x0000 }, { 80.0f, 0x2000 }, { 80.0f, 0x4000 }, { 80.0f, 0x6000 },
    { 80.0f, 0x8000 }, { 80.0f, 0xA000 }, { 80.0f, 0xC000 }, { 80.0f, 0xE000 },
};

// "Random" looking pattern
static VecPolar sGrassPatternMixed[] = {
    { 40.0f, 0x0666 }, { 40.0f, 0x2CCC }, { 40.0f, 0x5999 }, { 40.0f, 0x8667 }, { 20.0f, 0xC000 }, { 80.0f, 0x1333 },
    { 80.0f, 0x4000 }, { 80.0f, 0x6CCC }, { 80.0f, 0x9334 }, { 80.0f, 0xACCD }, { 80.0f, 0xC667 }, { 60.0f, 0xE000 },
};

typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ VecPolar* positions;
} ObjGrassUnitPattern; // size = 0x8

static ObjGrassUnitPattern sGrassPatterns[2] = {
    { ARRAY_COUNT(sGrassPatternCircle), sGrassPatternCircle },
    { ARRAY_COUNT(sGrassPatternMixed), sGrassPatternMixed },
};

#ifdef NON_MATCHING
// The game inlines these into ObjGrassUnit_Init.
static s32 ObjGrassUnit_SpawnObjGrass(Actor* self, PlayState* play) {
    play->grassManager =
        (ObjGrass*)Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_GRASS, 0.0f, 0.0f, 0.0f, 0, 0, 0, -1, 1);
    if (play->grassManager != NULL) {
        play->grassManager->actor.room = self->room;
        return true;
    }
    return false;
}

static s32 ObjGrassUnit_SpawnObjGrassCarry0(Actor* self, PlayState* play) {
    play->grassCarry0 =
        (ObjGrassCarry*)Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_GRASS_CARRY, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 1);
    if (play->grassCarry0 != NULL) {
        play->grassCarry0->actor.room = self->room;
        return true;
    }
    return false;
}

static s32 ObjGrassUnit_SpawnObjGrassCarry1(Actor* self, PlayState* play) {
    play->grassCarry1 =
        (ObjGrassCarry*)Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_GRASS_CARRY, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1, 1);
    if (play->grassCarry1 != NULL) {
        play->grassCarry1->actor.room = self->room;
        return true;
    }
    return false;
}

static s32 ObjGrassUnit_IsUnderwater(PlayState* play, Vec3f* pos) {
    WaterBox* waterBox;
    f32 waterSurface;
    s32 bgId;

    if (BgCheck_GetWaterSurface(play, &play->colCtx, pos->x, pos->z, &waterSurface, &waterBox, &bgId) &&
        (pos->y < waterSurface)) {
        return true;
    }
    return false;
}

// 36 words off (2 words short): the game reads grassUnitInitialized through a literal 0xCD5F added to play where armcc
// uses the play + 0xC000 base it keeps for the other three fields, keeps &grassManager->activeGrassGroups' page
// (grassManager + 0x2900) on the stack where armcc keeps grassManager, loads grassCarry1's grassManager store's
// operands in the other order, and allocates s0/s1 the other way round in the two Math_CosS/Math_SinS sums. Tried:
// mm's sGrassManager reads before grassManager is set (42 off), and each order of the distance multiplications.
void ObjGrassUnit_Init(Actor* self, PlayState* play2) {
    PlayState* play = play2;
    ObjGrassGroup* grassGroup;
    ObjGrass* grassManager;
    f32 homePosYSum;
    f32 tmp;
    s32 i;
    VecPolar* grassPos;
    CollisionPoly* poly;
    s32 bgId;
    ObjGrassElement* grassElem;
    ObjGrassUnitPattern* grassPattern;
    s8 dropTable = OBJGRASSUNIT_GET_DROPTABLE(self);

    if ((play->grassManager == NULL) && !ObjGrassUnit_SpawnObjGrass(self, play)) {
        Actor_Kill(self);
        return;
    }
    if ((play->grassCarry0 == NULL) && ObjGrassUnit_SpawnObjGrassCarry0(self, play)) {
        play->grassCarry0->grassManager = play->grassManager;
    }
    if ((play->grassCarry1 == NULL) && ObjGrassUnit_SpawnObjGrassCarry1(self, play)) {
        play->grassCarry1->grassManager = play->grassManager;
    }
    if (!play->grassUnitInitialized && (play->grassManager != NULL) && (play->grassCarry0 != NULL) &&
        (play->grassCarry1 != NULL)) {
        play->grassUnitInitialized = true;
        play->grassManager->grassCarry[0] = play->grassCarry0;
        play->grassManager->grassCarry[1] = play->grassCarry1;
        play->grassCarry0->grassManager = play->grassManager;
        play->grassCarry1->grassManager = play->grassManager;
    }

    grassManager = play->grassManager;
    if (grassManager->activeGrassGroups >= ARRAY_COUNT(grassManager->grassGroups)) {
        Actor_Kill(self);
        return;
    }

    homePosYSum = 0.0f;
    grassGroup = &grassManager->grassGroups[grassManager->activeGrassGroups];
    grassGroup->count = 0;
    grassGroup->unk_FF = 10;
    grassPattern = &sGrassPatterns[OBJGRASSUNIT_GET_PATTERN(self)];

    for (i = 0; i < grassPattern->count; i++) {
        grassElem = &grassGroup->elements[grassGroup->count];
        grassPos = &grassPattern->positions[i];

        grassElem->pos.x = self->home.pos.x + (Math_CosS(self->home.rot.y + grassPos->angle) * grassPos->distance);
        grassElem->pos.y = self->home.pos.y + 100.0f;
        grassElem->pos.z = self->home.pos.z + (Math_SinS(self->home.rot.y + grassPos->angle) * grassPos->distance);

        grassElem->pos.y = BgCheck_EntityRaycastFloor5(&play->colCtx, &poly, &bgId, self, &grassElem->pos);
        tmp = grassElem->pos.y - self->home.pos.y;
        if ((fabsf(tmp) < 80.0f) && (grassElem->pos.y > BGCHECK_Y_MIN)) {
            grassGroup->count++;
            grassElem->rotY = (s16)(Rand_Next() >> 0x10);
            grassElem->dropTable = dropTable;
            if (ObjGrassUnit_IsUnderwater(play, &grassElem->pos)) {
                grassElem->flags |= OBJ_GRASS_ELEM_UNDERWATER;
            }
            homePosYSum += grassElem->pos.y;
        }
    }
    if (grassGroup->count > 0) {
        grassManager->activeGrassGroups++;
        CopyF32(&grassGroup->homePos.x, &self->home.pos.x);
        grassGroup->homePos.y = (homePosYSum / grassGroup->count);
        CopyF32(&grassGroup->homePos.z, &self->home.pos.z);
    }
    Actor_Kill(self);
}
#endif
}
