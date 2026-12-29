// Background (scene and actor mesh) collision. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64bgcheck.h, as far as MM3D's matched functions (src/game/z_bgcheck.cpp) use it: their
// bytes confirm each field they read. CollisionPoly's three vertex words are the N64 header's union
// as one array (vtxData[0] is flags_vIA, [1] flags_vIB, [2] vIC). CollisionContext stops at the
// last field confirmed.
#ifndef MM3D_Z3DBGCHECK_H
#define MM3D_Z3DBGCHECK_H

#include "z3Dmath.h"

struct Actor;

#define SS_NULL 0xFFFF

// A floor's kind (SurfaceType_GetFloorType); named as in the N64 game.
#define FLOOR_TYPE_2 2
#define FLOOR_TYPE_3 3
#define FLOOR_TYPE_5 5
#define FLOOR_TYPE_8 8
#define FLOOR_TYPE_9 9
#define FLOOR_TYPE_14 14
#define FLOOR_TYPE_15 15
// A wall type's flags (sWallFlags, SurfaceType_GetWallFlags)
#define WALL_FLAG_0 (1 << 0)
#define WALL_FLAG_1 (1 << 1)
#define WALL_FLAG_2 (1 << 2)
#define WALL_FLAG_4 (1 << 4)
#define WALL_FLAG_5 (1 << 5)

// A surface's footstep sound for an unknown material (SurfaceType_GetSfxOffset)
#define SURFACE_SFX_OFFSET_DIRT 0
#define SURFACE_SFX_OFFSET_SAND 1
#define SURFACE_SFX_OFFSET_WATER_SHALLOW 4

#define BGCHECK_Y_MIN -32000.0f // what a floor raycast that hits nothing returns

#define COLPOLY_GET_NORMAL(n) ((n) * (1.0f / 32767))
#define COLPOLY_VTX_INDEX(vI) ((vI) & 0x1FFF)

// BgCheck_CheckLineImpl's checks
#define BGCHECK_CHECK_WALL (1 << 0)
#define BGCHECK_CHECK_FLOOR (1 << 1)
#define BGCHECK_CHECK_CEILING (1 << 2)

// What BgCheck_SphVsFirstPolyImpl skips
#define BGCHECK_IGNORE_NONE 0
#define BGCHECK_IGNORE_CEILING (1 << 0)
#define BGCHECK_IGNORE_WALL (1 << 1)
#define BGCHECK_IGNORE_FLOOR (1 << 2)

// Polygons a check passes through (CollisionPoly's xpFlags)
#define COLPOLY_IGNORE_NONE 0
#define COLPOLY_IGNORE_CAMERA (1 << 0)
#define COLPOLY_VIB_FLAG_4 (1 << 2) // vtxData[1]'s flags
#define COLPOLY_IGNORE_ENTITY (1 << 1)

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64bgcheck.h: a flag in a vertex word's top three bits.
#define COLPOLY_VTX_CHECK_FLAGS_ANY(vI, flags) ((vI) & (((flags) & 7) << 13))
#define COLPOLY_IS_FLOOR_CONVEYOR (1 << 0) // the flags of vtxData[1]

typedef struct CollisionPoly {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 vtxData[3]; // 0xE000 of the first two: flags; 0x1FFF: the vertex index
    /* 0x8 */ Vec3s normal;   // unit normal, -0x7FFF to 0x7FFF for -1.0 to 1.0
    /* 0xE */ char unk_E[0x2];
    /* 0x10 */ f32 dist; // plane distance from the origin along the normal; mm's is an s16 at 0xE, MM3D's a float
                         // (EnHorse_ResolveCollision loads it with vldr from 0x10)
} CollisionPoly;

// A linked list of SSNodes
typedef struct SSList {
    /* 0x0 */ u16 head; // index of the first node, or SS_NULL
} SSList;               // size = 0x2

typedef struct StaticLookup {
    /* 0x0 */ SSList floor;
    /* 0x2 */ SSList wall;
    /* 0x4 */ SSList ceiling;
} StaticLookup; // size = 0x6

#define BG_ACTOR_MAX 50
#define BGCHECK_SCENE BG_ACTOR_MAX
#define BGACTOR_IN_USE (1 << 0) // DynaCollisionContext.bgActorFlags: the slot holds an actor
#define BGACTOR_1 (1 << 1)      // the slot's actor is being deleted (DynaPoly_DeleteBgActor)
#define BGACTOR_NEG_ONE -1      // a DynaPolyActor's bgId with no slot
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64bgcheck.h.
#define BGACTOR_COLLISION_DISABLED (1 << 2)         // The collision of the bgActor is disabled
#define BGACTOR_CEILING_COLLISION_DISABLED (1 << 3) // The ceiling collision of the bgActor is ignored
#define BGACTOR_FLOOR_COLLISION_DISABLED (1 << 5)   // The floor collision of the bgActor is ignored
#define DYNAPOLY_INVALIDATE_LOOKUP (1 << 0)         // DynaCollisionContext.bitFlag

// A water box of the scene's collision; the N64 game's layout as far as it is known (EnTest5_Init reads it).
typedef struct WaterBox {
    /* 0x0 */ Vec3s minPos;
    /* 0x6 */ s16 xLength;
    /* 0x8 */ s16 zLength;
} WaterBox;

// A surface type's two data words (SurfaceType_GetData)
typedef struct SurfaceType {
    /* 0x0 */ u32 data[2];
} SurfaceType; // size = 0x8

typedef struct BgCamInfo {
    /* 0x0 */ u16 setting;
    /* 0x2 */ s16 count;
    /* 0x4 */ Vec3s* bgCamFuncData;
} BgCamInfo; // size = 0x8

#define COLHEADER_FLAG_RELOCATED (1 << 0) // the header's file offsets are addresses by now

// A mesh's collision. MM3D's layout differs from the N64 game's; only the fields its matched functions read.
// vtxList and polyList are 8 bytes later than the N64 header (CollisionHeader_GetVirtual).
typedef struct CollisionHeader {
    /* 0x00 */ u16 flags; // COLHEADER_FLAG_*
    /* 0x02 */ char unk_02[0x12];
    /* 0x14 */ u16 numBgCams;
    /* 0x16 */ u16 numWaterBoxes;
    /* 0x18 */ Vec3s* vtxList;
    /* 0x1C */ CollisionPoly* polyList;
    /* 0x20 */ SurfaceType* surfaceTypeList; // the N64 game's is at 0x1C (SurfaceType_GetData)
    /* 0x24 */ BgCamInfo* bgCamList;
    /* 0x28 */ WaterBox* waterBoxes;
} CollisionHeader;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64bgcheck.h.
typedef struct ScaleRotPos {
    /* 0x00 */ Vec3f scale;
    /* 0x0C */ Vec3s rot;
    /* 0x14 */ Vec3f pos;
} ScaleRotPos; // size = 0x20

// A DynaPolyActor's collision in the scene's DynaCollisionContext; the N64 game's layout as far as it is known.
typedef struct BgActor {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ struct CollisionHeader* colHeader;
    /* 0x08 */ char unk_08[0xC];
    /* 0x14 */ ScaleRotPos prevTransform;
    /* 0x34 */ ScaleRotPos curTransform;
    /* 0x54 */ char unk_54[0x18];
} BgActor; // size = 0x6C

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64bgcheck.h.
typedef struct SSNode {
    /* 0x0 */ s16 polyId;
    /* 0x2 */ u16 next; // index of the next node, or SS_NULL
} SSNode;               // size = 0x4

typedef struct DynaSSNodeList {
    /* 0x0 */ SSNode* tbl;
    /* 0x4 */ char unk_4[0x8];
} DynaSSNodeList; // size = 0xC

// A polygon of the dynamic collision: DynaCollisionContext.polyList has 0x20 bytes an entry, the header's 0x14.
typedef struct Unk2372E8Poly {
    /* 0x00 */ CollisionPoly poly;
    /* 0x14 */ Vec3f unk_14; // the unit normal in floats (0x1D3CE0, 0x2373FC)
} Unk2372E8Poly;             // size = 0x20

typedef struct DynaCollisionContext {
    /* 0x0000 */ u8 bitFlag; // DYNAPOLY_*
    /* 0x0001 */ char unk_0001[0x3];
    /* 0x0004 */ BgActor bgActors[BG_ACTOR_MAX];
    /* 0x151C */ u16 bgActorFlags[BG_ACTOR_MAX]; // BGACTOR_*
    /* 0x1580 */ Unk2372E8Poly* polyList;
    /* 0x1584 */ Vec3f* vtxList; // floats, where the header's are Vec3s
    /* 0x1588 */ char unk_1588[0x8];
    /* 0x1590 */ DynaSSNodeList polyNodes;
    /* 0x159C */ char unk_159C[0x10];
} DynaCollisionContext; // size = 0x15AC

typedef struct CollisionContext {
    /* 0x00 */ struct CollisionHeader* colHeader; // the scene's static collision
    /* 0x04 */ Vec3f minBounds;                   // the collision's bounding box
    /* 0x10 */ Vec3f maxBounds;
    /* 0x1C */ Vec3i subdivAmount;    // subdivisions of the static collision on each axis
    /* 0x28 */ Vec3f subdivLength;    // their lengths
    /* 0x34 */ Vec3f subdivLengthInv; // and their inverses
    /* 0x40 */ StaticLookup* lookupTbl;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ DynaCollisionContext dyna;
    /* 0x15FC */ u32 flags; // bit 0 reverses conveyors (Great Bay Temple's water); the N64 game's +0x146C
} CollisionContext;         // size = 0x1600: PlayState.colCtx runs up to actorCtx

typedef struct StaticLineTest {
    /* 0x00 */ StaticLookup* lookup;
    /* 0x04 */ SSList* ssList;
    /* 0x08 */ CollisionContext* colCtx;
    /* 0x0C */ u16 xpFlags1;
    /* 0x0E */ u16 xpFlags2;
    /* 0x10 */ Vec3f* posA;
    /* 0x14 */ Vec3f* posB;
    /* 0x18 */ Vec3f* outPos;
    /* 0x1C */ CollisionPoly** outPoly;
    /* 0x20 */ f32 outDistSq;
    /* 0x24 */ f32 checkDist;
    /* 0x28 */ s32 bccFlags;
    /* 0x2C */ struct Actor* actor;
} StaticLineTest; // size = 0x30

#endif
