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

// A floor's kind (SurfaceType_GetFloorType); the N64 game's FLOOR_TYPE_8 is the only one named here.
#define FLOOR_TYPE_8 8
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
#define COLPOLY_IGNORE_ENTITY (1 << 1)

typedef struct CollisionPoly {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 vtxData[3]; // 0xE000 of the first two: flags; 0x1FFF: the vertex index
    /* 0x8 */ Vec3s normal;   // unit normal, -0x7FFF to 0x7FFF for -1.0 to 1.0
    /* 0xE */ s16 dist;       // plane distance from the origin along the normal
} CollisionPoly;              // size = 0x10

// A linked list of SSNodes
typedef struct SSList {
    /* 0x0 */ u16 head; // index of the first node, or SS_NULL
} SSList;               // size = 0x2

typedef struct StaticLookup {
    /* 0x0 */ SSList floor;
    /* 0x2 */ SSList wall;
    /* 0x4 */ SSList ceiling;
} StaticLookup; // size = 0x6

typedef struct CollisionContext {
    /* 0x00 */ struct CollisionHeader* colHeader; // the scene's static collision
    /* 0x04 */ Vec3f minBounds;                   // the collision's bounding box
    /* 0x10 */ Vec3f maxBounds;
    /* 0x1C */ Vec3i subdivAmount;    // subdivisions of the static collision on each axis
    /* 0x28 */ Vec3f subdivLength;    // their lengths
    /* 0x34 */ Vec3f subdivLengthInv; // and their inverses
    /* 0x40 */ StaticLookup* lookupTbl;
    /* 0x44 */ char unk_44[0x15B8];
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
