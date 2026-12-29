// Actor colliders and the frame's collision check lists (z_collision_check.cpp).
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64collision_check.h. MM3D's
// CollisionCheck_OC, CollisionCheck_Damage, CollisionCheck_LineOCCheck and Collider_DestroyTris
// compile to the same bytes over these layouts, which confirms each field they use.
#ifndef MM3D_Z3DCOLLISION_H
#define MM3D_Z3DCOLLISION_H

#include "z3Dmath.h"

struct Actor;
struct PlayState;

typedef struct Collider {
    /* 0x00 */ struct Actor* actor; // the actor it is attached to
    /* 0x04 */ struct Actor* at;    // the actor of what it hit as an AT collider
    /* 0x08 */ struct Actor* ac;    // likewise as an AC collider
    /* 0x0C */ struct Actor* oc;    // likewise as an OC collider
    /* 0x10 */ u8 atFlags;          // AT_*
    /* 0x11 */ u8 acFlags;          // AC_*
    /* 0x12 */ u8 ocFlags1;         // OC1_*
    /* 0x13 */ u8 ocFlags2;         // OC2_*: which OC colliders it collides with
    /* 0x14 */ u8 colMaterial;
    /* 0x15 */ u8 shape; // ColliderShape
} Collider;              // size = 0x18

typedef struct ColliderElementDamageInfoAT {
    /* 0x0 */ u32 dmgFlags;
    /* 0x4 */ u8 effect;
    /* 0x5 */ u8 damage;
} ColliderElementDamageInfoAT; // size = 0x8

typedef struct ColliderElementDamageInfoAC {
    /* 0x0 */ u32 dmgFlags;
    /* 0x4 */ u8 effect;
    /* 0x5 */ u8 defense;
    /* 0x6 */ Vec3s hitPos;    // the point of contact
} ColliderElementDamageInfoAC; // size = 0xC

typedef struct ColliderElement {
    /* 0x00 */ ColliderElementDamageInfoAT atDmgInfo;
    /* 0x08 */ ColliderElementDamageInfoAC acDmgInfo;
    /* 0x14 */ u8 elemMaterial;
    /* 0x15 */ u8 atElemFlags; // ATELEM_*
    /* 0x16 */ u8 acElemFlags; // ACELEM_*
    /* 0x17 */ u8 ocElemFlags; // OCELEM_*
    /* 0x18 */ Collider* atHit;
    /* 0x1C */ Collider* acHit;
    /* 0x20 */ struct ColliderElement* atHitElem;
    /* 0x24 */ struct ColliderElement* acHitElem;
} ColliderElement; // size = 0x28

typedef struct ColliderTrisElement {
    /* 0x00 */ ColliderElement base;
    /* 0x28 */ TriNorm dim;
} ColliderTrisElement; // size = 0x5C

typedef struct ColliderCylinder {
    /* 0x00 */ Collider base;
    /* 0x18 */ ColliderElement elem;
    /* 0x40 */ Cylinderf dim;
} ColliderCylinder; // size = 0x58

// A sphere's model-space and world-space forms; CollisionCheck_SetJntSphHitFX steps elements by 0x50.
typedef struct ColliderJntSphElementDim {
    /* 0x00 */ Spheref modelSphere;
    /* 0x10 */ Spheref worldSphere;
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 limbIndex;
} ColliderJntSphElementDim; // size = 0x28

typedef struct ColliderJntSphElement {
    /* 0x00 */ ColliderElement base;
    /* 0x28 */ ColliderJntSphElementDim dim;
} ColliderJntSphElement; // size = 0x50

typedef struct ColliderJntSph {
    /* 0x00 */ Collider base;
    /* 0x18 */ s32 count;
    /* 0x1C */ ColliderJntSphElement* elements;
} ColliderJntSph; // size = 0x20

typedef struct ColliderSphere {
    /* 0x00 */ Collider base;
    /* 0x18 */ ColliderElement elem;
    /* 0x40 */ ColliderJntSphElementDim dim;
} ColliderSphere;

typedef struct ColliderQuadDim {
    /* 0x00 */ Vec3f quad[4];
    /* 0x30 */ Vec3s dcMid; // midpoint of vectors d, c
    /* 0x36 */ Vec3s baMid; // midpoint of vectors b, a
    /* 0x3C */ f32 acDist;  // distance to the nearest AC collision this frame
} ColliderQuadDim;          // size = 0x40

// A quad collider; Collider_QuadSetNearestAC reads dcMid at 0x70 and acDist at 0x7C.
typedef struct ColliderQuad {
    /* 0x00 */ Collider base;
    /* 0x18 */ ColliderElement elem;
    /* 0x40 */ ColliderQuadDim dim;
} ColliderQuad; // size = 0x80

typedef struct ColliderTris {
    /* 0x00 */ Collider base;
    /* 0x18 */ s32 count;
    /* 0x1C */ ColliderTrisElement* elements;
} ColliderTris; // size = 0x20

// A collider's initial values (Collider_SetCylinder). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, its
// ColliderInit, ColliderElementInit and ColliderCylinderInit; MM3D's cylinder is a Cylinderf, as zeldaret/oot3d's.
// En_M_Fire1's sCylinderInit (0x67F044) confirms the layout.
typedef struct ColliderInit {
    /* 0x0 */ u8 colMaterial;
    /* 0x1 */ u8 atFlags;
    /* 0x2 */ u8 acFlags;
    /* 0x3 */ u8 ocFlags1;
    /* 0x4 */ u8 ocFlags2;
    /* 0x5 */ u8 shape;
} ColliderInit; // size = 0x6

typedef struct ColliderElementDamageInfoATInit {
    /* 0x0 */ u32 dmgFlags;
    /* 0x4 */ u8 effect;
    /* 0x5 */ u8 damage;
} ColliderElementDamageInfoATInit; // size = 0x8

typedef struct ColliderElementDamageInfoACInit {
    /* 0x0 */ u32 dmgFlags;
    /* 0x4 */ u8 effect;
    /* 0x5 */ u8 defense;
} ColliderElementDamageInfoACInit; // size = 0x8

typedef struct ColliderElementInit {
    /* 0x00 */ u8 elemMaterial;
    /* 0x04 */ ColliderElementDamageInfoATInit atDmgInfo;
    /* 0x0C */ ColliderElementDamageInfoACInit acDmgInfo;
    /* 0x14 */ u8 atElemFlags;
    /* 0x15 */ u8 acElemFlags;
    /* 0x16 */ u8 ocElemFlags;
} ColliderElementInit; // size = 0x18

typedef struct ColliderCylinderInit {
    /* 0x00 */ ColliderInit base;
    /* 0x08 */ ColliderElementInit elem;
    /* 0x20 */ Cylinderf dim;
} ColliderCylinderInit; // size = 0x38

// A base without ocFlags2, which Collider_SetCylinderType1 sets to OC2_TYPE_1.
typedef struct ColliderInitType1 {
    /* 0x0 */ u8 colMaterial;
    /* 0x1 */ u8 atFlags;
    /* 0x2 */ u8 acFlags;
    /* 0x3 */ u8 ocFlags1;
    /* 0x4 */ u8 shape;
} ColliderInitType1; // size = 0x5

typedef struct ColliderCylinderInitType1 {
    /* 0x00 */ ColliderInitType1 base;
    /* 0x08 */ ColliderElementInit elem;
    /* 0x20 */ Cylinderf dim;
} ColliderCylinderInitType1; // size = 0x38

// zeldaret/mm's ColliderQuadDimInit and ColliderQuadInit; En_Jso's sQuadInit (0x67AF70) confirms the layout.
typedef struct ColliderQuadDimInit {
    /* 0x00 */ Vec3f quad[4];
} ColliderQuadDimInit; // size = 0x30

typedef struct ColliderQuadInit {
    /* 0x00 */ ColliderInit base;
    /* 0x08 */ ColliderElementInit elem;
    /* 0x20 */ ColliderQuadDimInit dim;
} ColliderQuadInit; // size = 0x50

// MM3D's model sphere is a Spheref, where mm's is a Sphere16 (Collider_SetSphere copies 16 bytes).
typedef struct ColliderJntSphElementDimInit {
    /* 0x00 */ u8 limbIndex;
    /* 0x04 */ Spheref modelSphere;
    /* 0x14 */ s16 scale;
} ColliderJntSphElementDimInit; // size = 0x18

// A jointed-sphere collider's initial values (Collider_SetJntSph). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// its ColliderJntSphElementInit and ColliderJntSphInit; Obj_Flowerpot's sJntSphInit (0x68A958) confirms the layout.
typedef struct ColliderJntSphElementInit {
    /* 0x00 */ ColliderElementInit base;
    /* 0x18 */ ColliderJntSphElementDimInit dim;
} ColliderJntSphElementInit; // size = 0x30

typedef struct ColliderJntSphInit {
    /* 0x00 */ ColliderInit base;
    /* 0x08 */ s32 count;
    /* 0x0C */ ColliderJntSphElementInit* elements;
} ColliderJntSphInit; // size = 0x10

typedef struct ColliderSphereInit {
    /* 0x00 */ ColliderInit base;
    /* 0x08 */ ColliderElementInit elem;
    /* 0x20 */ ColliderJntSphElementDimInit dim;
} ColliderSphereInit; // size = 0x38

// A triangles collider's initial values (Collider_SetTris). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, its
// ColliderTrisElementDimInit, ColliderTrisElementInit and ColliderTrisInit; En_Peehat's sTrisInit (0x6802B4) and
// BgKin2Picture_Init's 60-byte element stride confirm the layout.
typedef struct ColliderTrisElementDimInit {
    /* 0x00 */ Vec3f vtx[3];
} ColliderTrisElementDimInit; // size = 0x24

typedef struct ColliderTrisElementInit {
    /* 0x00 */ ColliderElementInit base;
    /* 0x18 */ ColliderTrisElementDimInit dim;
} ColliderTrisElementInit; // size = 0x3C

typedef struct ColliderTrisInit {
    /* 0x00 */ ColliderInit base;
    /* 0x08 */ s32 count;
    /* 0x0C */ struct ColliderTrisElementInit* elements;
} ColliderTrisInit; // size = 0x10

typedef struct OcLine {
    /* 0x00 */ Linef line;
    /* 0x18 */ u16 ocFlags;
} OcLine; // size = 0x1C

// MM3D's: a collider's at and ac, which CollisionCheck_HitEffects keeps (0x4C877C to 0x4C8794) to skip a pair it has
// had (0x4C8710, 0x4C8748).
typedef struct Unk4C8694 {
    /* 0x0 */ struct Actor* at;
    /* 0x4 */ struct Actor* ac;
} Unk4C8694; // size = 0x8

typedef struct CollisionCheckContext {
    /* 0x000 */ s16 colATCount;
    /* 0x002 */ u16 sacFlags;
    /* 0x004 */ Collider* colAT[50];
    /* 0x0CC */ s32 colACCount;
    /* 0x0D0 */ Collider* colAC[60];
    /* 0x1C0 */ s32 colOCCount;
    /* 0x1C4 */ Collider* colOC[50];
    /* 0x28C */ s32 colLineCount;
    /* 0x290 */ OcLine* colLine[3];
    /* 0x29C */ u32 unk_29C; // MM3D's from here on: how many of the pairs are set (0x4C8798)
    /* 0x2A0 */ Unk4C8694 unk_2A0[16];
} CollisionCheckContext; // size = 0x320

typedef enum ColliderShape {
    /* 0 */ COLSHAPE_JNTSPH,
    /* 1 */ COLSHAPE_CYLINDER,
    /* 2 */ COLSHAPE_TRIS,
    /* 3 */ COLSHAPE_QUAD,
    /* 4 */ COLSHAPE_SPHERE,
    /* 5 */ COLSHAPE_MAX
} ColliderShape;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64collision_check.h.
#define COL_MATERIAL_HIT0 0
#define COL_MATERIAL_HIT3 3
#define COL_MATERIAL_HIT4 4
#define COL_MATERIAL_HIT5 5
#define COL_MATERIAL_METAL 9
#define COL_MATERIAL_NONE 10
#define COL_MATERIAL_HIT1 1
#define COL_MATERIAL_HIT2 2
#define COL_MATERIAL_HIT6 6
#define COL_MATERIAL_WOOD 11
#define COL_MATERIAL_HARD 12

#define AT_NONE 0
#define AT_ON (1 << 0)          // can have AT collisions
#define AT_HIT (1 << 1)         // had an AT collision
#define AT_BOUNCED (1 << 2)     // had an AT collision with an AC_HARD collider
#define AT_TYPE_PLAYER (1 << 3) // has player-aligned damage
#define AT_TYPE_ENEMY (1 << 4)  // has enemy-aligned damage
#define AT_TYPE_OTHER (1 << 5)  // has damage aligned with neither

#define AC_NONE 0
#define AC_ON (1 << 0)                // can have AC collisions
#define AC_HIT (1 << 1)               // had an AC collision
#define AC_HARD (1 << 2)              // AT colliders bounce off it
#define AC_TYPE_PLAYER AT_TYPE_PLAYER // takes player-aligned damage
#define AC_TYPE_OTHER AT_TYPE_OTHER   // takes damage aligned with neither
#define SAC_ON (1 << 0)               // CollisionCheck_SetAT, SetAC and SetOC refuse new colliders
#define AC_NO_DAMAGE (1 << 6)         // does not take damage
#define AC_BOUNCED (1 << 7)           // an AT collider bounced off it

#define OC1_NONE 0
#define OC1_ON (1 << 0)      // can have OC collisions
#define OC1_HIT (1 << 1)     // had an OC collision
#define OC1_NO_PUSH (1 << 2) // does not push other colliders away

#define OC1_TYPE_PLAYER (1 << 3)
#define OC1_TYPE_1 (1 << 4)
#define OC1_TYPE_2 (1 << 5)
#define OC1_TYPE_ALL (OC1_TYPE_PLAYER | OC1_TYPE_1 | OC1_TYPE_2)

#define OC2_NONE 0
#define OC2_HIT_PLAYER (1 << 0) // had an OC collision with OC type player
#define OC2_UNK1 (1 << 1)       // no OC collisions with OC2_UNK2
#define OC2_UNK2 (1 << 2)       // no OC collisions with OC2_UNK1
#define OC2_TYPE_PLAYER (1 << 3)
#define OC2_TYPE_1 OC1_TYPE_1
#define OC2_TYPE_2 OC1_TYPE_2

#define ELEM_MATERIAL_UNK0 0
#define ELEM_MATERIAL_UNK1 1
#define ELEM_MATERIAL_UNK2 2
#define ELEM_MATERIAL_UNK3 3
#define ELEM_MATERIAL_UNK4 4
#define ELEM_MATERIAL_UNK5 5

#define ATELEM_NONE 0
#define ATELEM_ON (1 << 0)      // can have AT collisions
#define ATELEM_HIT (1 << 1)     // had an AT collision
#define ATELEM_NEAREST (1 << 2) // only the nearest AC collision counts
#define ATELEM_SFX_NORMAL (0 << 3)
#define ATELEM_SFX_HARD (1 << 3) // always the hard deflection sound
#define ATELEM_SFX_WOOD (2 << 3)
#define ATELEM_SFX_NONE (3 << 3) // no hit sound
#define ATELEM_UNK7 (1 << 7)
#define ACELEM_NONE 0
#define ACELEM_ON (1 << 0)        // can have AC collisions
#define ACELEM_HIT (1 << 1)       // had an AC collision
#define ACELEM_HOOKABLE (1 << 2)  // can be hooked
#define ACELEM_NO_DAMAGE (1 << 4) // takes no damage
#define OCELEM_NONE 0

#define OCELEM_ON (1 << 0)  // can have OC collisions
#define OCELEM_HIT (1 << 1) // had an OC collision

#define ATELEM_AT_HITMARK (1 << 5)   // a hitmark and hit effects even on a hard surface
#define ACELEM_NO_AT_INFO (1 << 3)   // the AT collider learns nothing of the hit
#define OCELEM_UNK2 (1 << 2)         // the AC collider learns nothing of the hit
#define ATELEM_DREW_HITMARK (1 << 6) // Already drew hitmark for this frame
#define ACELEM_DRAW_HITMARK (1 << 7) // Draw hitmark for AC collision this frame.

// What an AT collider's damage is (atDmgInfo.dmgFlags), the N64 game's names.
#define DMG_DEKU_NUT (1 << 0x00)
#define DMG_DEKU_STICK (1 << 0x01)
#define DMG_ZORA_BOOMERANG (1 << 0x04)
#define DMG_NORMAL_ARROW (1 << 0x05)
#define DMG_HOOKSHOT (1 << 0x07)
#define DMG_FIRE_ARROW (1 << 0x0B)
#define DMG_ICE_ARROW (1 << 0x0C)
#define DMG_LIGHT_ARROW (1 << 0x0D)
#define DMG_DEKU_BUBBLE (1 << 0x10)
#define DMG_THROWN_OBJECT (1 << 0x16)

typedef s32 (*ColChkResetFunc)(struct PlayState*, Collider*);
typedef void (*ColChkApplyFunc)(struct PlayState*, CollisionCheckContext*, Collider*);
typedef void (*ColChkVsFunc)(struct PlayState*, CollisionCheckContext*, Collider*, Collider*);
typedef s32 (*ColChkLineFunc)(struct PlayState*, CollisionCheckContext*, Collider*, Vec3f*, Vec3f*);

extern ColChkResetFunc sATResetFuncs[COLSHAPE_MAX];         // 0x006686E4
extern ColChkResetFunc sACResetFuncs[COLSHAPE_MAX];         // 0x006686F8
extern ColChkResetFunc sOCResetFuncs[COLSHAPE_MAX];         // 0x0066870C
extern ColChkVsFunc sOCVsFuncs[COLSHAPE_MAX][COLSHAPE_MAX]; // 0x006687CC
extern ColChkApplyFunc sApplyDamageFuncs[COLSHAPE_MAX];     // 0x00668830
extern ColChkLineFunc sOCLineCheckFuncs[COLSHAPE_MAX];      // 0x00668844

// mm's SurfaceMaterial values (FUN_00237588, mm's SurfaceType_GetMaterial), as far as they are used.
#define SURFACE_MATERIAL_DIRT 0
#define SURFACE_MATERIAL_SAND 1
#define SURFACE_MATERIAL_SNOW 14

#endif
